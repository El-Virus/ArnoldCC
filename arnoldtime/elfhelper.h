#ifndef ELFHELPER_H
#define ELFHELPER_H
#include "elfwalker.h"

#ifdef ELFHELPER_WANT_CALL_CONSTRUCTORS
#define ELFHELPER_NEED_DYN
#define ELFHELPER_CALL_CONSTRUCTORS ELFHELPER_CALL_CONSTRUCTORS_()
#else
#define ELFHELPER_CALL_CONSTRUCTORS
#endif

#ifdef ELFHELPER_WANT_CALL_DESTRUCTORS
#ifdef LIBC_LINKED
#define ELFHELPER_CALL_DESTRUCTORS if (elfhelper_fini_) { elfhelper_fini_(); }
#else
#define ELFHELPER_CALL_DESTRUCTORS ELFHELPER_CALL_DESTRUCTORS_()
#endif
#else
#define ELFHELPER_CALL_DESTRUCTORS
#endif

#ifdef ELFHELPER_WANT_SYSINFO
#define ELFHELPER_NEED_AUXV
#define ehsysinfo elfhelper_auxv_.sysinfo
#endif

#ifdef ELFHELPER_NEED_DYN
#define ELFHELPER_NEED_PHDR
static struct dyn_s elfhelper_dyn_;
#endif

#ifdef ELFHELPER_NEED_PHDR
#define ELFHELPER_NEED_AUXV
static struct phdr_s elfhelper_phdr_;
#endif

#ifdef ELFHELPER_NEED_AUXV
static struct auxv_s elfhelper_auxv_;
#endif

static struct stack_params_s elfhelper_params_s_;
#define ehargc elfhelper_params_s_.argc
#define ehargv elfhelper_params_s_.argv
#define ehenvp elfhelper_params_s_.envp
#define ehauxv elfhelper_params_s_.auxv

static fini_fn_t elfhelper_fini_;

static void ELFHELPER_INIT(const uintptr_t *stack, fini_fn_t fini) {
	elfhelper_params_s_ = get_stack_params(stack);
	elfhelper_fini_ = fini;
#ifdef ELFHELPER_NEED_AUXV
	elfhelper_auxv_ = walk_auxv(&elfhelper_params_s_);
#endif
#ifdef ELFHELPER_NEED_PHDR
	elfhelper_phdr_ = get_and_walk_phdr(&elfhelper_auxv_);
#endif
#ifdef ELFHELPER_NEED_DYN
	elfhelper_dyn_ = get_and_walk_dyn(&elfhelper_phdr_);
#endif
}

#ifdef ELFHELPER_WANT_CALL_CONSTRUCTORS
static void ELFHELPER_CALL_CONSTRUCTORS_() {
	if (elfhelper_dyn_.init != NULL)
		elfhelper_dyn_.init(ehargc, ehargv, ehenvp);

	if (elfhelper_dyn_.init_array == NULL || elfhelper_dyn_.init_array_sz == 0)
		return;

	size_t init_array_count = elfhelper_dyn_.init_array_sz / sizeof(*elfhelper_dyn_.init_array);
	for (size_t i = 0; i < init_array_count; i++)
		elfhelper_dyn_.init_array[i](ehargc, ehargv, ehenvp);
}
#endif

// This is a partial replacement for https://sourceware.org/bugzilla/show_bug.cgi?id=27772
#if defined(ELFHELPER_WANT_CALL_DESTRUCTORS) && !defined(LIBC_LINKED)
static void ELFHELPER_CALL_DESTRUCTORS_() {
	if (elfhelper_dyn_.fini_array != NULL && elfhelper_dyn_.fini_array_sz != 0) {
		size_t fini_array_count = elfhelper_dyn_.fini_array_sz / sizeof(*elfhelper_dyn_.fini_array);

		for (size_t i = fini_array_count; i > 0;)
			elfhelper_dyn_.fini_array[--i]();
	}

	if (elfhelper_dyn_.fini != NULL)
		elfhelper_dyn_.fini();
}
#endif

#endif /* ELFHELPER_H */
