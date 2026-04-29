// Arithmetic.h
// Created on Apr 22 2026 by DoppelGengar
// Last modified on Apr 29 2026 by DoppelGengar
// Header file for the Arithmetic concept.

#pragma once

#include <concepts>

namespace dppl
{
	// This concept encompasses all integral or floating-point types
	// that satisfy the std::is_arithmetic boolean function.
	template <typename T> concept arithmetic = std::is_arithmetic_v<T>;
}