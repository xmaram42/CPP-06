/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 21:22:30 by maram             #+#    #+#             */
/*   Updated: 2026/04/20 00:04:56 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
    (void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
    (void)other;
    return (*this);
}

ScalarConverter::~ScalarConverter()
{
}

bool ScalarConverter::isInt(const std::string &literals)
{
    int i = 0;
    
    if(literals.empty())
    return(false);
    if(literals[0] == '+' || literals[0] == '-')
    i++;
    if(literals[i] == '\0')
    return(false);
    
    while(literals[i])
    {
        if(!std::isdigit(literals[i]))
        return(false);
        i++;
    }
    return(true);
}
 
bool ScalarConverter::isFloat(const std::string &literals)
{
    int i = 0;
    bool hasDot = false;
    bool hasDigit = false;

    if (literals.empty())
        return (false);

    if (literals[i] == '+' || literals[i] == '-')
        i++;

    while (literals[i] && literals[i] != 'f')
    {
        if (std::isdigit(literals[i]))
            hasDigit = true;
        else if (literals[i] == '.')
        {
            if (hasDot)
                return (false);
            hasDot = true;
        }
        else
            return (false);
        i++;
    }

    if (literals[i] != 'f')
        return (false);

    if (!hasDot || !hasDigit)
        return (false);

    if (i != (int)literals.length() - 1)
        return (false);

    return (true);
}
bool ScalarConverter::isDouble(const std::string &literals)
{
    int i = 0;
    bool dot = false;
    bool digit = false;
    
    if (literals.empty())
        return (false);
    if (literals[i] == '+' || literals[i] == '-')
        i++;
    while (literals[i])
    {
        if(std::isdigit(literals[i]))
            digit = true;
        else if (literals[i] == '.')
        {
            if (dot)
                return (false);
            dot = true;
        }
        else 
            return(false);
        i++;
    }
    if (!dot || !digit)
        return (false);
    return(true);
}
bool ScalarConverter::isPseudo(const std::string &literals)
{
    if (literals == "nan" || literals == "nanf"
        || literals == "+inf" || literals == "-inf"
        || literals == "+inff" || literals == "-inff")
        return (true);
    return (false);
}
void ScalarConverter::convert(const std::string &literals)
{
    if (literals.length() == 1 && !std::isdigit(literals[0]))
    {
        char l = literals[0];
        std::cout << "char: '" << l << "'" << std::endl;
        std::cout << "int: " << static_cast<int>(l) << std::endl;
        std::cout << "float: " << static_cast<float>(l) << ".0f" << std::endl;
        std::cout << "double: " << static_cast<double>(l) << ".0" << std::endl;
        return;
    }

    if (isInt(literals))
    {
        int num = std::atoi(literals.c_str());

        if (num >= 32 && num <= 126)
            std::cout << "char: '" << static_cast<char>(num) << "'" << std::endl;
        else if (num >= 0 && num <= 127)
            std::cout << "char: Non displayable" << std::endl;
        else
            std::cout << "char: impossible" << std::endl;

        std::cout << "int: " << num << std::endl;
        std::cout << "float: " << static_cast<float>(num) << ".0f" << std::endl;
        std::cout << "double: " << static_cast<double>(num) << ".0" << std::endl;
        return;
    }

    if (isPseudo(literals))
    {
        if (literals == "nan" || literals == "nanf")
        {
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
            std::cout << "float: nanf" << std::endl;
            std::cout << "double: nan" << std::endl;
        }
        else if (literals == "+inf" || literals == "+inff")
        {
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
            std::cout << "float: +inff" << std::endl;
            std::cout << "double: +inf" << std::endl;
        }
        else if (literals == "-inf" || literals == "-inff")
        {
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
            std::cout << "float: -inff" << std::endl;
            std::cout << "double: -inf" << std::endl;
        }
        return;
    }

    if (isFloat(literals))
    {
        float num = std::atof(literals.c_str());

        if (num >= 32 && num <= 126)
            std::cout << "char: '" << static_cast<char>(num) << "'" << std::endl;
        else if (num >= 0 && num <= 127)
            std::cout << "char: Non displayable" << std::endl;
        else
            std::cout << "char: impossible" << std::endl;

        if (num > 2147483647.0f || num < -2147483648.0f)
            std::cout << "int: impossible" << std::endl;
        else
            std::cout << "int: " << static_cast<int>(num) << std::endl;

        std::cout << std::fixed << std::setprecision(1);
        std::cout << "float: " << num << "f" << std::endl;
        std::cout << "double: " << static_cast<double>(num) << std::endl;
        return;
    }

    if (isDouble(literals))
    {
        double num = std::atof(literals.c_str());

        if (num >= 32 && num <= 126)
            std::cout << "char: '" << static_cast<char>(num) << "'" << std::endl;
        else if (num >= 0 && num <= 127)
            std::cout << "char: Non displayable" << std::endl;
        else
            std::cout << "char: impossible" << std::endl;

        if (num > 2147483647.0 || num < -2147483648.0)
            std::cout << "int: impossible" << std::endl;
        else
            std::cout << "int: " << static_cast<int>(num) << std::endl;

        std::cout << std::fixed << std::setprecision(1);
        std::cout << "float: " << static_cast<float>(num) << "f" << std::endl;
        std::cout << "double: " << num << std::endl;
        return;
    }
    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    std::cout << "float: impossible" << std::endl;
    std::cout << "double: impossible" << std::endl;
}