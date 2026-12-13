/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ASTPrint.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rrichard <rrichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 16:13:02 by rrichard          #+#    #+#             */
/*   Updated: 2025/11/25 18:25:03 by rrichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stack>
#include <iostream>

#include "AST.hpp"

void	print2D( const ASTNode* node, const std::string& prefix, bool isLeft, bool isRoot )
{
	if (!node)
		return ;

	if (node->right)
		print2D(node->right.get(), prefix + (isRoot ? "" : (isLeft ? "│   " : "    ")), false, false);

	std::cout << prefix;
	if (!isRoot)
		std::cout << (isLeft ? "└── " : "┌── ");
	std::cout << node->value << std::endl;

	if (node->left)
		print2D(node->left.get(), prefix + (isRoot ? "" : (isLeft ? "    " : "│   ")), true, false);
}

std::string toInfix( const std::string& formula )
{
	std::stack<std::string>	_stack;

	for (const auto& c : formula)
	{
		if (c == '0' || c == '1' || (isalpha(c)))
			_stack.push(std::string(1, c));
		else if (c == '!')
		{
			if (_stack.empty())
				throw std::runtime_error("Error: missing operand for '!");
			std::string	operand = _stack.top();
			_stack.pop();
			std::string subExpr = "(!" + operand + ")";
			_stack.push(subExpr); 
		}
		else if (c == '&' || c == '|' || c == '^' || c == '>' || c == '=')
		{
			if (_stack.size() < 2)
				throw std::runtime_error("Error: missing operand for binary operator");
			std::string	operand2 = _stack.top();
			_stack.pop();
			std::string	operand1 = _stack.top();
			_stack.pop();
			std::string	opStr(1, c);
			std::string	subExpr = "(" + operand1 + " " + opStr + " " + operand2 + ")";
			_stack.push(subExpr);
		}
		else
			throw std::runtime_error("Error: operator not supported");
	}
	if (_stack.size() != 1)
		throw std::runtime_error("Error: wrong expression");
	return(_stack.top());
}

void	printASTFormula( const std::string& formula )
{
	std::string					infix;
	std::unique_ptr<ASTNode>	ast;

	infix = toInfix(formula);
	ast = toAST(infix);
	print2D(ast.get());
}

void	printASTFormulaNNF( const std::string& formula )
{
	std::string					infix;
	std::unique_ptr<ASTNode>	ast;

	infix = toInfix(formula);
	ast = toAST(infix);
	ast = eliminateImplications(std::move(ast));
	ast = transformASTtoNNF(std::move(ast));
	print2D(ast.get());
}