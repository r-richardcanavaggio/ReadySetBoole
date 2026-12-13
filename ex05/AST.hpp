/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AST.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rrichard <rrichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 15:44:31 by rrichard          #+#    #+#             */
/*   Updated: 2025/11/24 16:12:16 by rrichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <cctype>
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <string>
#include <memory>
#include <stdexcept>
#include <optional>

enum class NodeType
{
	FALSE,
	TRUE,
	NEGATION,
	CONJUNCTION,
	DISJUNCTION,
	EXCLUSIVE_DISJUNCTION,
	MATERIAL_CONDITION,
	LOGICAL_EQUIVALENCE,
	VARIABLE,
};

struct Node;
using NodePtr = std::unique_ptr<Node>;

struct Node
{
	NodeType	type;
	std::string	value;
	NodePtr     left = nullptr, right = nullptr;
};

class TokenStream
{
	private:
		const std::string	str;
		std::size_t			pos = 0;

	public:
		bool		isAtEnd() const { return pos >= str.size(); }
		const char&	peek() const
		{
			if (isAtEnd())
				throw std::runtime_error("Error: Unexpected end of input.");
			return str[pos];
		}
		const char& advance()
		{
			if (isAtEnd())
				throw std::runtime_error("Error: Unexpected end of input.");
			return str[pos++];
		}
		bool	match( char c )
		{
			if (!isAtEnd() && peek() == c)
			{
				advance();
				return true;
			}
			return false;
		}
		std::optional<char>	matchAny( std::initializer_list<char> ops )
		{
			for (auto op : ops)
			{
				if (peek() == op)
				{
					advance();
					return op;
				}
			}
			return std::nullopt;
		}
		const char&		consume( char expected )
		{
			if (isAtEnd())
				throw std::runtime_error("Error: Unexpected end of input.");
			if (peek() != expected)
				throw std::runtime_error("Error: Unexpected char.");
			return advance();
		}
};

class AST
{
private:
	TokenStream	stream;

    NodePtr parsePrimary()
    {
    	switch (stream.peek())
		{
			case '(':
				stream.advance();
				auto	expr = parseFormula();
				stream.consume(')');
				return expr;
		}
    	else if (*it == '0' || *it == '1')
    	{
    		NodeType	type = (*it == '0') ? NodeType::FALSE : NodeType::TRUE;
    		std::string	value(1, *it);
    		it++;
    		return std::make_unique<Node>(type, value);
    	}
    	else if (isalpha(*it))
    	{
    		std::string	value(1, *it);
    		it++;
    		return (std::make_unique<Node>(NodeType::VARIABLE, value));
    	}
    	else
    		throw std::runtime_error("Unexpected token: " + std::string(1, *it));
    }
    NodePtr	parseFactor()
    {
    	if (stream.match('!'))
    	{
    		auto	operand = parseFactor();
    		return (std::make_unique<Node>(NodeType::NEGATION, "!", std::move(operand)));
    	}
  		return parsePrimary();
    }
    NodePtr	parseTerm()
    {
    	auto	left = parseFactor(it, end);

    	while (stream.match('&'))
    	{
    		auto	right = parseFactor(it, end);
    		left = std::make_unique<Node>(NodeType::CONJUNCTION, "&", std::move(left), std::move(right));
    	}
    	return left;
    }
    NodePtr	parseDisjunction()
    {
		auto	left = parseTerm();

		while (char op = stream.matchAny({'^','|'})
		{
			auto	right = parseTerm(it, end);
			if (op == '^')
				left = std::make_unique<Node>(NodeType::EXCLUSIVE_DISJUNCTION, "^", std::move(left), std::move(right));
			else // op == '|'
				left = std::make_unique<Node>(NodeType::DISJUNCTION, "|", std::move(left), std::move(right));
		}
		return left;
    }
    NodePtr	parseImplication()
    {
		auto	left = parseDisjunction();

		while (stream.match('>'))
		{
			auto	right = parseDisjunction();
			left = std::make_unique<Node>(NodeType::MATERIAL_CONDITION, ">", std::move(left), std::move(right));
		}
		return left;
    }
    NodePtr	parseFormula()
    {
		auto	left = parseImplication();

		while (stream.match('='))
		{
			auto	right = parseImplication();
			left = std::make_unique<Node>(NodeType::LOGICAL_EQUIVALENCE, "=", std::move(left), std::move(right));
		}
		return left;
    }
    
public:
	NodePtr	parse( const std::string& formula )
	{
		std::string				input(formula);

		input.erase(' ');
		auto	ast = parseFormula();
		if (it != input.end())
			throw std::runtime_error("Error: Unexpected token at end of input.");
		return ast;
	}
    void	print()
};

// AST Helpers
void						print2D( const ASTNode*, const std::string& prefix = "", bool isLeft = false, bool isRoot = true );
std::unique_ptr<ASTNode>	transformASTtoNNF( std::unique_ptr<ASTNode>, bool neg = false );
std::unique_ptr<ASTNode>	eliminateImplications( std::unique_ptr<ASTNode> node );
void						computeToRpn( ASTNode*, std::string& );
std::unique_ptr<ASTNode>	toAST( const std::string& );
std::string                 toInfix( const std::string& formula );
void						printASTFormula( const std::string& );
void						printASTFormulaNNF( const std::string& );
std::string					negation_normal_form( const std::string& );