#pragma once

#include "tokenizer.hpp"

namespace Node {
	struct Expression {
		Token intLiteral;
	};

	struct Exit {
		Expression expression;
	};
}