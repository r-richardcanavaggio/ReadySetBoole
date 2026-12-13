/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rrichard <rrichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 10:52:15 by rrichard          #+#    #+#             */
/*   Updated: 2025/12/02 13:59:15 by rrichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

bool	evaluate( const std::string& formula )
{
	std::stack<bool>	_stack;

	for (const auto& c : formula)
	{
		if (c == '0' || c == '1')
			_stack.push(c == '0' ? false : true);
		else
		{
			if (c == '!')
			{
				if (_stack.empty())
					throw std::runtime_error("Error: missing operand for '!");
				bool operand = _stack.top();
				_stack.pop();
				_stack.push(!operand);
			}
			else
			{
				if (_stack.size() < 2)
					throw std::runtime_error("Error: missing operand for binary operator");
				bool right = _stack.top(); _stack.pop();
				bool left = _stack.top(); _stack.pop();
				if (c == '&')
					_stack.push(left && right);
				else if (c == '|')
					_stack.push(left || right);
				else if (c == '^')
					_stack.push(left ^ right);
				else if (c == '>')
					_stack.push(!left || right);
				else if (c == '=')
					_stack.push(left == right);
				else
					throw std::runtime_error("Error: operator not supported");
			}
		}
	}
	if (_stack.size() != 1)
		throw std::runtime_error("Error: wrong expression.");
	return (_stack.top());
}
