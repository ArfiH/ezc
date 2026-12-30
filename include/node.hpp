#pragma once

#include "tokenizer.hpp"
#include <variant>
#include <vector>

namespace Node {
	struct ExpressionIntLiteral {
		Token intLiteral;
	};

	struct ExpressionIdentifier {
		Token identifier;
	};
	
	struct Expression {
		std::variant<ExpressionIntLiteral, ExpressionIdentifier> expr;
	};

	struct Exit {
		Expression exitExpr;
	};

	struct Let {
		Token identifier;
		Expression letExpr;
	};

	struct Statement {
		std::variant<Exit, Let> statement;
	};

	struct Program {
		std::vector<Statement> statements;
	};
}