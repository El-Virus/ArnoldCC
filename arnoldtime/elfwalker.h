#ifndef ELFWALKER_H
#define ELFWALKER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <elf.h>

#ifndef ARCH_BITS
#error ARCH_BITS is undefined
#endif

#ifndef CAT2
#define CAT2(first,second,third) first##second##third
#define EXPAND_CAT2(first,second,third) CAT2(first,second,third)
#endif

#define ElfBB_auxv_t EXPAND_CAT2(Elf,ARCH_BITS,_auxv_t)
#define ElfBB_Phdr EXPAND_CAT2(Elf,ARCH_BITS,_Phdr)
#define ElfBB_Dyn EXPAND_CAT2(Elf,ARCH_BITS,_Dyn)

typedef void (*init_fn_t)(int, char **, char **);
typedef void (*fini_fn_t)(void);

struct stack_params_s {
	int argc;
	char **argv;
	char **envp;
	const ElfBB_auxv_t *auxv;
};
#define EMPTY_stack_params_s (struct stack_params_s){0, NULL, NULL, NULL}

struct auxv_s {
	const ElfBB_auxv_t *base;
	size_t count;

	const ElfBB_Phdr *phdr;
	size_t phent;
	size_t phnum;
	void *sysinfo;
};
#define EMPTY_auxv_s (struct auxv_s){NULL, 0, 0, 0, 0, 0}

struct phdr_s {
	const ElfBB_Phdr *base;
	size_t count;
	uintptr_t bias;

	const ElfBB_Phdr *dynamic;
};
#define EMPTY_phdr_s (struct phdr_s){NULL, 0, 0, NULL}

struct dyn_s {
	const ElfBB_Dyn *base;
	size_t count;

	init_fn_t init;
	init_fn_t *init_array;
	size_t init_array_sz;

	fini_fn_t fini;
	fini_fn_t *fini_array;
	size_t fini_array_sz;
};
#define EMPTY_dyn_s (struct dyn_s){NULL, 0, NULL, NULL, 0, NULL, NULL, 0}

static struct stack_params_s get_stack_params(const uintptr_t *stack) {
	struct stack_params_s params = EMPTY_stack_params_s;
	params.argc = stack[0];
	params.argv = (char **)&stack[1];
	params.envp = (char **)&stack[params.argc + 2];

#ifndef ELFWALKER_SKIP_AUXV
	char **p;
	for (p = params.envp; *p != NULL; p++);
	params.auxv = (const ElfBB_auxv_t *)(p + 1);
#endif

	return params;
}

static struct auxv_s walk_auxv(const struct stack_params_s *params) {
	if (params->auxv == NULL)
		return EMPTY_auxv_s;
	struct auxv_s auxv = EMPTY_auxv_s;

	const ElfBB_auxv_t *p = auxv.base = params->auxv;
	for (; p->a_type != AT_NULL; p++) {
		auxv.count++;
		switch (p->a_type) {
			case AT_PHDR:
				auxv.phdr = (ElfBB_Phdr *)p->a_un.a_val;
				break;
			case AT_PHENT:
				auxv.phent = (size_t)p->a_un.a_val;
				break;
			case AT_PHNUM:
				auxv.phnum = (size_t)p->a_un.a_val;
				break;
			case AT_SYSINFO:
				auxv.sysinfo = (void *)p->a_un.a_val;
				break;
		}
	}

	return auxv;
}

static struct phdr_s get_and_walk_phdr(const struct auxv_s *auxv) {
	if (auxv->phdr == NULL || auxv->phnum == 0 || auxv->phent != sizeof(ElfBB_Phdr))
		return EMPTY_phdr_s;

	struct phdr_s phdr = EMPTY_phdr_s;
	phdr.base = auxv->phdr;
	phdr.count = auxv->phnum;

	bool missing_bias = true;
	for (size_t i = 0; i < phdr.count; i++) {
		const ElfBB_Phdr entry = phdr.base[i];
		switch (entry.p_type) {
			case PT_PHDR:
				phdr.bias = (uintptr_t)phdr.base - (uintptr_t)entry.p_vaddr;
				missing_bias = false;
				break;
			case PT_DYNAMIC:
				phdr.dynamic = &entry;
				break;
		}
	}

	if (missing_bias)
		return EMPTY_phdr_s;

	return phdr;
}

static struct dyn_s get_and_walk_dyn(const struct phdr_s *phdr) {
	if (phdr->dynamic == NULL)
		return EMPTY_dyn_s;
	struct dyn_s dyn = EMPTY_dyn_s;

	dyn.base = (ElfBB_Dyn *)(phdr->bias + (uintptr_t)phdr->dynamic->p_vaddr);
	dyn.count = phdr->dynamic->p_memsz / sizeof(*dyn.base);

	for (size_t i = 0; i < dyn.count; i++) {
		const ElfBB_Dyn entry = dyn.base[i];
		if (entry.d_tag == DT_NULL)
			break;

		switch (entry.d_tag) {
			case DT_INIT:
				dyn.init = (init_fn_t)(phdr->bias + (uintptr_t)entry.d_un.d_ptr);
				break;
			case DT_FINI:
				dyn.fini = (fini_fn_t)(phdr->bias + (uintptr_t)entry.d_un.d_ptr);
				break;
			case DT_INIT_ARRAY:
				dyn.init_array = (init_fn_t *)(phdr->bias + (uintptr_t)entry.d_un.d_ptr);
				break;
			case DT_FINI_ARRAY:
				dyn.fini_array = (fini_fn_t *)(phdr->bias + (uintptr_t)entry.d_un.d_ptr);
				break;
			case DT_INIT_ARRAYSZ:
				dyn.init_array_sz = (size_t)entry.d_un.d_val;
				break;
			case DT_FINI_ARRAYSZ:
				dyn.fini_array_sz = (size_t)entry.d_un.d_val;
				break;
		}
	}

	return dyn;
}

#endif /* ELFWALKER_H */
