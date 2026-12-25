#pragma once
#include "location.hpp"

namespace AST {
	class MetaContainer {
		protected:
			struct {
				yy::location location = yy::location();
			} meta;

		public:
			virtual ~MetaContainer() = 0;

			void setLocation(const yy::location location) {
				this->meta.location = location;
			}
	};

	inline MetaContainer::~MetaContainer() = default;
}
