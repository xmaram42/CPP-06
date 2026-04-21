/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 00:25:31 by maram             #+#    #+#             */
/*   Updated: 2026/04/20 00:25:32 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Serializer.hpp"
#include "Data.hpp"

int main()
{
    Data data;
    data.id = 42;
    data.name = "Maram";

    Data* original = &data;

    uintptr_t raw = Serializer::serialize(original);
    Data* restored = Serializer::deserialize(raw);

    std::cout << "Original pointer: " << original << std::endl;
    std::cout << "Serialized value: " << raw << std::endl;
    std::cout << "Restored pointer: " << restored << std::endl;

    if (original == restored)
        std::cout << "Pointers are equal" << std::endl;
    else
        std::cout << "Pointers are NOT equal" << std::endl;

    std::cout << "Data id: " << restored->id << std::endl;
    std::cout << "Data name: " << restored->name << std::endl;

    return (0);
}