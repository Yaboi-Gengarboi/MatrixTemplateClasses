// DoppelLib
// TMatrixStatic.h
// Created on Apr 18 2026 by DoppelGengar
// Last modified on Apr 29 2026 by DoppelGengar
// Header file for the TMatrixStatic template class.

#pragma once

#include "Arithmetic.h"

#include <compare>
#include <concepts>
#include <initializer_list>
#include <ostream>
#include <stdexcept>
#include <string>

namespace dppl
{
    // A C++ Template class that functionally acts as a 2-dimensional array, creating a 
    // simple yet efficient and effective way of storing data in a grid.
    // A TMatrixStatic has its dimensions known at compile time, which although restrictive,
    // it enables certain optimizations to be made.
    // A TMatrixStatic can only be used with a type T that satisfies the conditions of std::semiregular:
    // As stated in cppreference.com at https://en.cppreference.com/cpp/concepts/semiregular:
    // 
    // "The semiregular concept specifies that a type is both copyable and default constructible. 
    // It is satisfied by types that behave similarly to built-in types like int, except that 
    // they need not support comparison with ==."
    template <std::semiregular T, std::size_t Rows, std::size_t Columns> class TMatrixStatic
    {
        public:

        using value_type = T;
        using size_type = std::size_t;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using const_pointer = const T*;
        using reference = T&;
        using const_reference = const T&;

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                                       Iterator Class                                      //                               
        ///////////////////////////////////////////////////////////////////////////////////////////////

        class iterator
        {
            T* _ptr;

            public:

            constexpr iterator(T* ptr = nullptr) : _ptr(ptr) {}

            constexpr T& operator * () const
            {
                return *_ptr;
            }

            constexpr T* operator -> () const
            {
                return _ptr;
            }

            constexpr iterator& operator ++ ()
            {
                ++_ptr;
                return *this;
            }

            constexpr iterator operator ++ (int)
            {
                iterator temp = *this;
                ++_ptr;
                return temp;
            }

            constexpr bool operator == (const iterator& other) const
            {
                return _ptr == other._ptr;
            }

            constexpr bool operator != (const iterator& other) const
            {
                return _ptr != other._ptr;
            }

            constexpr bool operator < (const iterator& other) const
            {
                return _ptr < other._ptr;
            }

            constexpr bool operator <= (const iterator& other) const
            {
                return _ptr <= other._ptr;
            }

            constexpr bool operator > (const iterator& other) const
            {
                return _ptr > other._ptr;
            }

            constexpr bool operator >= (const iterator& other) const
            {
                return _ptr >= other._ptr;
            }

            constexpr std::strong_ordering operator <=> (const iterator& other) const
            {
                return _ptr <=> other._ptr;
            }
        };

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                                    Const Iterator Class                                   // 
        ///////////////////////////////////////////////////////////////////////////////////////////////

        class const_iterator
        {
            const T* _ptr;

            public:

            constexpr const_iterator(const T* ptr = nullptr) : _ptr(ptr) {}

            constexpr const T& operator * () const
            {
                return *_ptr;
            }

            constexpr const T* operator -> () const
            {
                return _ptr;
            }

            constexpr iterator& operator ++ ()
            {
                ++_ptr;
                return *this;
            }

            constexpr iterator operator ++ (int)
            {
                iterator temp = *this;
                ++_ptr;
                return temp;
            }

            constexpr bool operator == (const const_iterator& other) const
            {
                return _ptr == other._ptr;
            }

            constexpr bool operator != (const const_iterator& other) const
            {
                return _ptr != other._ptr;
            }

            constexpr bool operator < (const const_iterator& other) const
            {
                return _ptr < other._ptr;
            }

            constexpr bool operator <= (const const_iterator& other) const
            {
                return _ptr <= other._ptr;
            }

            constexpr bool operator > (const const_iterator& other) const
            {
                return _ptr > other._ptr;
            }

            constexpr bool operator >= (const const_iterator& other) const
            {
                return _ptr >= other._ptr;
            }

            constexpr std::strong_ordering operator <=> (const const_iterator& other) const
            {
                return _ptr <=> other._ptr;
            }
        };

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                                  Reverse Iterator Class                                   //                               
        ///////////////////////////////////////////////////////////////////////////////////////////////

        class reverse_iterator
        {
            T* _ptr;

            public:

            constexpr reverse_iterator(T* ptr = nullptr) : _ptr(ptr) {}

            constexpr T& operator * () const
            {
                return *_ptr;
            }

            constexpr T* operator -> () const
            {
                return _ptr;
            }

            constexpr reverse_iterator& operator ++ ()
            {
                --_ptr;
                return *this;
            }

            constexpr reverse_iterator operator ++ (int)
            {
                reverse_iterator temp = *this;
                --_ptr;
                return temp;
            }

            constexpr bool operator == (const reverse_iterator& other) const
            {
                return _ptr == other._ptr;
            }

            constexpr bool operator != (const reverse_iterator& other) const
            {
                return _ptr != other._ptr;
            }

            constexpr bool operator < (const reverse_iterator& other) const
            {
                return _ptr < other._ptr;
            }

            constexpr bool operator <= (const reverse_iterator& other) const
            {
                return _ptr <= other._ptr;
            }

            constexpr bool operator > (const reverse_iterator& other) const
            {
                return _ptr > other._ptr;
            }

            constexpr bool operator >= (const reverse_iterator& other) const
            {
                return _ptr >= other._ptr;
            }

            constexpr std::strong_ordering operator <=> (const reverse_iterator& other) const
            {
                return _ptr <=> other._ptr;
            }
        };

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                              Const Reverse Iterator Class                                 //                               
        ///////////////////////////////////////////////////////////////////////////////////////////////

        class const_reverse_iterator
        {
            const T* _ptr;

            public:

            constexpr const_reverse_iterator(const T* ptr = nullptr) : _ptr(ptr) {}

            constexpr const T& operator * () const
            {
                return *_ptr;
            }

            constexpr const_reverse_iterator& operator ++ () const
            {
                --_ptr;
                return *this;
            }

            constexpr const_reverse_iterator operator ++ (int)
            {
                const_reverse_iterator temp = *this;
                --_ptr;
                return temp;
            }

            constexpr bool operator == (const const_reverse_iterator& other) const
            {
                return _ptr == other._ptr;
            }

            constexpr bool operator != (const const_reverse_iterator& other) const
            {
                return _ptr != other._ptr;
            }

            constexpr bool operator < (const const_reverse_iterator& other) const
            {
                return _ptr < other._ptr;
            }

            constexpr bool operator <= (const const_reverse_iterator& other) const
            {
                return _ptr <= other._ptr;
            }

            constexpr bool operator > (const const_reverse_iterator& other) const
            {
                return _ptr > other._ptr;
            }

            constexpr bool operator >= (const const_reverse_iterator& other) const
            {
                return _ptr >= other._ptr;
            }

            constexpr std::strong_ordering operator <=> (const const_reverse_iterator& other) const
            {
                return _ptr <=> other._ptr;
            }
        };

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                              Private Variables and Functions                              //
        ///////////////////////////////////////////////////////////////////////////////////////////////

        private:

        pointer _data = nullptr;

        // Allocates memory and assigns it to the _data pointer.
        // If the Rows or Columns are set to 0, no memory is allocated.
        constexpr void _allocateMemory()
        {
            if (Rows == 0 || Columns == 0)
                _data = nullptr;
            else
                _data = new value_type[size()];
        }

        // Deallocates the memory assigned to the _data pointer.
        // The _data pointer is then set to nullptr.
        constexpr void _deallocateMemory() noexcept
        {
            delete[] _data;
            _data = nullptr;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                   Constructors, Assignment Operators and Destructor                   //
        ///////////////////////////////////////////////////////////////////////////////////////////

        public:

        // Default constructor.
        // Creates an empty TMatrixStatic.
        constexpr TMatrixStatic() noexcept
        {
            _allocateMemory();
        }

        // value_type constructor.
        // Sets every element of the TMatrixStatic to value.
        // If the Rows or Colums are set to 0, an empty TMatrixStatic is created instead.
        constexpr TMatrixStatic(const_reference value)
        {
            _allocateMemory();

            if (_data)
            {
                for (size_type i = 0; i < size(); ++i)
                    _data[i] = value;
            }
        }

        // 2-dimensional std::initializer_list constructor.
        // Copies elements from the 2-dimensional std::initializer_list to the TMatrixStatic.
        constexpr TMatrixStatic(std::initializer_list<std::initializer_list<value_type>> matrix)
        {
            _allocateMemory();
            size_type index = 0;

            if (_data)
            {
                for (const std::initializer_list<value_type> row : matrix)
                {
                    for (const_reference value : row)
                    {
                        _data[index] = value;
                        ++index;
                    }
                }
            }
        }

        // Pointer constructor.
        // Copies the elements from the given block of memory to the TMatrixStatic.
        // Does nothing if the given pointer is nullptr.
        constexpr TMatrixStatic(const_pointer data)
        {
            _allocateMemory();
            copyFrom(data);
        }

        // Copy constructor.
        // Copies the elements from the other TMatrixStatic to the elements of this one.
        constexpr TMatrixStatic(const TMatrixStatic& other)
        {
            _allocateMemory();
            copyFrom(other);
        }

        // Move constructor.
        // Moves the data from the given TMatrixStatic to this one.
        constexpr TMatrixStatic(TMatrixStatic&& other) noexcept
        {
            _data = other._data;
            other._data = nullptr;
        }

        // Constructs the TMatrixStatic from another type of TMatrixStatic.
        // This constructor doesn't replace the copy constructor, it's called only when U != T.
        template <std::semiregular U, size_type R, size_type C>
        explicit constexpr TMatrixStatic(const TMatrixStatic<U, R, C>& other)
        {
            if (_data != nullptr && other.getData() != nullptr)
            {
                constexpr size_type row_size = (R < Rows) ? R : Rows;
                constexpr size_type col_size = (C < Columns) ? C : Columns;

                for (size_type row_index = 0; row_index < row_size; ++row_index)
                {
                    for (size_type col_index = 0; col_index < col_size; ++col_index)
                        setElement(row_index, col_index, static_cast<T>(other.getElement(row_index, col_index)));
                }
            }
        }

        // 2-dimensional std::initializer_list assignment operator.
        // Copies elements from the 2-dimensional std::initializer_list to the TMatrixStatic.
        constexpr TMatrixStatic& operator = (std::initializer_list<std::initializer_list<value_type>> matrix)
        {
            size_type index = 0;

            if (_data)
            {
                for (const std::initializer_list<value_type> row : matrix)
                {
                    for (const_reference value : row)
                    {
                        _data[index] = value;
                        ++index;
                    }
                }
            }

            return *this;
        }

        // Copy assignment operator.
        constexpr TMatrixStatic& operator = (const TMatrixStatic& other) noexcept
        {
            copyFrom(other);
            return *this;
        }

        // Move assignment operator.
        constexpr TMatrixStatic& operator = (TMatrixStatic&& other) noexcept
        {
            moveFrom(other);
            return *this;
        }

        // Destructor.
        // Deallocates the memory assigned to the TMatrixStatic.
        constexpr ~TMatrixStatic() noexcept
        {
            _deallocateMemory();
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                    Size Functions                                     //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the amount of elements of the TMatrixStatic.
        constexpr size_type elementCount() const noexcept
        {
            return Rows * Columns;
        }

        // Returns the amount of elements of the TMatrixStatic.
        constexpr size_type size() const noexcept
        {
            return Rows * Columns;
        }

        // Returns the amount of rows of the TMatrixStatic.
        constexpr size_type rowCount() const noexcept
        {
            return Rows;
        }

        // Returns the amount of columns of the TMatrixStatic.
        constexpr size_type columnCount() const noexcept
        {
            return Columns;
        }

        // Returns the size of each row of the TMatrixStatic.
        constexpr size_type rowSize() const noexcept
        {
            return Columns;
        }

        // Returns the size of each column of the TMatrixStatic.
        constexpr size_type columnSize() const noexcept
        {
            return Rows;
        }

        // Returns the internal offset of the element of the TMatrixStatic at the given row and column.
        constexpr size_type getElementIndex(size_type row_index, size_type column_index) const noexcept
        {
            return (row_index * Columns) + column_index;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                               Element Access Functions                                //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the element at the given index of the TMatrixStatic.
        // Does NOT perform bounds-checking.
        constexpr reference getElement(size_type n)
        {
            return _data[n];
        }

        // Returns the element at the given index of the TMatrixStatic.
        // Does NOT perform bounds-checking.
        constexpr const_reference getElement(size_type n) const
        {
            return _data[n];
        }

        // Returns the element at [row][col].
        // Does NOT perform bounds-checking.
        constexpr reference getElement(size_type row, size_type col)
        {
            return _data[getElementIndex(row, col)];
        }

        // Returns the element at [row][col].
        // Does NOT perform bounds-checking.
        constexpr const_reference getElement(size_type row, size_type col) const
        {
            return _data[getElementIndex(row, col)];
        }

        // Sets the element at the given index to the given value.
        // Does NOT perform bounds-checking.
        constexpr void setElement(size_type n, const_reference value)
        {
            _data[n] = value;
        }

        // Sets the element at [row][col] to the given value.
        // Does NOT perform bounds-checking.
        constexpr void setElement(size_type row, size_type col, const_reference value)
        {
            _data[getElementIndex(row, col)] = value;
        }

        // Returns the element at the given index of the TMatrixStatic.
        // Throws a std::out_of_range if given an invalid index.
        constexpr reference getElement_Safe(size_type n)
        {
            if (n >= size())
                throw std::out_of_range("Invalid matrix index");

            return _data[n];
        }

        // Returns the element at the given index of the TMatrixStatic.
        // Throws a std::out_of_range if given an invalid index.
        constexpr const_reference getElement_Safe(size_type n) const
        {
            if (n >= size())
                throw std::out_of_range("Invalid matrix index");

            return _data[n];
        }

        // Returns the element at [row][col].
        // Throws a std::out_of_range if given an invalid index.
        constexpr reference getElement_Safe(size_type row, size_type col)
        {
            if (row >= Rows)
                throw std::out_of_range("Invalid row index");
            if (col >= Columns)
                throw std::out_of_range("Invalid column index");

            return _data[getElementIndex(row, col)];
        }

        // Returns the element at [row][col].
        // Throws a std::out_of_range if given an invalid index.
        constexpr const_reference getElement_Safe(size_type row, size_type col) const
        {
            if (row >= Rows)
                throw std::out_of_range("Invalid row index");
            if (col >= Columns)
                throw std::out_of_range("Invalid column index");

            return _data[getElementIndex(row, col)];
        }

        // Sets the element at the given index to the given value.
        // Throws a std::out_of_range if given an invalid index.
        constexpr void setElement_Safe(size_type n, const_reference value)
        {
            if (n >= size())
                throw std::out_of_range("Invalid matrix index");

            _data[n] = value;
        }

        // Sets the element at [row][col] to the given value.
        // Throws a std::out_of_range if given an invalid index.
        constexpr void setElement_Safe(size_type row, size_type col, const_reference value)
        {
            if (row >= Rows)
                throw std::out_of_range("Invalid row index");
            if (col >= Columns)
                throw std::out_of_range("Invalid column index");

            _data[getElementIndex(row, col)] = value;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                Pointers and Iterators                                 //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the pointer of the data of the TMatrixStatic.
        constexpr pointer getData() noexcept
        {
            return _data;
        }

        // Returns the pointer of the data of the TMatrixStatic.
        constexpr const_pointer getData() const noexcept
        {
            return _data;
        }

        // Returns the pointer to 1 past the end of the data of the TMatrixStatic.
        constexpr pointer getDataEnd() noexcept
        {
            return _data + size();
        }

        // Returns the pointer of 1 past the end of the data of the TMatrixStatic.
        constexpr const_pointer getDataEnd() const noexcept
        {
            return _data + size();
        }

        // Returns a pointer to the first element of the given row.
        constexpr pointer getRowStart(size_type row_index) noexcept
        {
            if (_data == nullptr)
                return nullptr;

            return _data + (Columns * row_index);
        }

        // Returns a pointer to one past the last element of the given row.
        constexpr pointer getRowEnd(size_type row_index) noexcept
        {
            if (_data == nullptr)
                return nullptr;

            return _data + ((Columns + 1) * row_index);
        }

        // Returns an iterator pointing to the first element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr iterator begin() noexcept
        {
            return iterator(_data);
        }

        // Returns a constant iterator pointing to the first element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr const_iterator begin() const noexcept
        {
            return const_iterator(_data);
        }

        // Returns a constant iterator pointing to the first element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr const_iterator cbegin() const noexcept
        {
            return const_iterator(_data);
        }

        // Returns an iterator pointing to one past the last element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr iterator end() noexcept
        {
            return iterator(_data + size());
        }

        // Returns a constant iterator pointing to one past the last element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr const_iterator end() const noexcept
        {
            return const_iterator(_data + size());
        }

        // Returns a constant iterator pointing to one past the last element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr const_iterator cend() const noexcept
        {
            return const_iterator(_data + size());
        }

        // Returns a reverse iterator pointing to the last element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr reverse_iterator rbegin() noexcept
        {
            if (_data == nullptr)
                return reverse_iterator(nullptr);

            return reverse_iterator(_data + size() - 1);
        }

        // Returns a constant reverse iterator pointing to the last element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr const_reverse_iterator rbegin() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data + size() - 1);
        }

        // Returns a constant reverse iterator pointing to the last element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr const_reverse_iterator crbegin() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data + size() - 1);
        }

        // Returns a reverse iterator pointing to one before the first element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr reverse_iterator rend() noexcept
        {
            if (_data == nullptr)
                return reverse_iterator(nullptr);

            return reverse_iterator(_data - 1);
        }

        // Returns a constant reverse iterator pointing to one before the first element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr const_reverse_iterator rend() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data - 1);
        }

        // Returns a constant reverse iterator pointing to one before the first element of the TMatrixStatic.
        // Returns a nullptr iterator if the TMatrixStatic is empty.
        constexpr const_reverse_iterator crend() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data - 1);
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                              Copy and Move Functions                                  //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Copies the elements from the other TMatrixStatic to the elements of this one.
        constexpr void copyFrom(const TMatrixStatic& other) noexcept
        {
            if (_data && other._data)
            {
                for (size_type i = 0; i < size(); ++i)
                    _data[i] = other._data[i];
            }
        }

        // Copies the elements from the given block of memory to the TMatrixStatic.
        // Does nothing if the given pointer is nullptr.
        constexpr void copyFrom(const_pointer data)
        {
            if (_data && data)
            {
                for (size_type i = 0; i < size(); ++i)
                    _data[i] = data[i];
            }
        }

        // Copies the elements from this TMatrixStatic to the elements of the other one.
        constexpr void copyTo(TMatrixStatic& other) const noexcept
        {
            if (_data && other._data)
            {
                for (size_type i = 0; i < size(); ++i)
                    other._data[i] = _data[i];
            }
        }

        // Copies the elements from this TMatrixStatic to the given block of memory.
        // Does nothing if the given pointer is nullptr.
        constexpr void copyTo(const_pointer data) const
        {
            if (_data && data)
            {
                for (size_type i = 0; i < size(); ++i)
                    data[i] = _data[i];
            }
        }

        // Moves the data from the given TMatrixStatic to this one.
        // Deallocates the currently assigned memory.
        constexpr void moveFrom(TMatrixStatic& other) noexcept
        {
            _deallocateMemory();
            _data = other._data;
            other._data = nullptr;
        }

        // Moves the data from the given block of memory to this TMatrixStatic.
        // Deallocates the currently assigned memory.
        constexpr void moveFrom(const_pointer data) noexcept
        {
            _deallocateMemory();
            _data = data;
            data = nullptr;
        }

        // Swaps the data of this TMatrixStatic with the given one.
        constexpr void swapWith(TMatrixStatic& other) noexcept
        {
            pointer tempPtr = _data;
            _data = other._data;
            other._data = tempPtr;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                            Indexing Operator Overloads                                //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the element at the given index the TMatrixStatic.
        // Does NOT perform bounds-checking.
        constexpr reference operator [] (size_type index)
        {
            return getElement(index);
        }

        // Returns the element at the given index the TMatrixStatic.
        // Does NOT perform bounds-checking.
        constexpr const_reference operator [] (size_type index) const
        {
            return getElement(index);
        }

        // Returns the element at [row][col].
        // Does NOT perform bounds-checking.
        constexpr reference operator () (size_type row, size_type col)
        {
            return getElement(row, col);
        }

        // Returns the element at [row][col].
        // Does NOT perform bounds-checking.
        constexpr const_reference operator () (size_type row, size_type col) const
        {
            return getElement(row, col);
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                             String and Output Functions                               //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Writes the given row of the TMatrixStatic to the given output stream.
        // Writes an empty row if given an invalid index.
        void outputRow(std::ostream& os, size_type row) const
        {
            if (size() == 0 || _data == nullptr)
                os << "{ }";
            else if (row >= Rows)
                os << "{ }";
            else
            {
                os << "{ ";

                for (size_type column_index = 0; column_index < Columns - 1; ++column_index)
                    os << getElement(row, column_index) << ", ";

                os << getElement(row, Columns - 1) << " }";
            }
        }

        // Writes the given TMatrixStatic to the given output stream.
        // Writes an empty row if given an invalid index.
        void outputMatrix(std::ostream& os) const
        {
            if (size() == 0 || _data == nullptr)
                os << "{ }";
            else
            {
                os << "{\n";

                for (size_type row_index = 0; row_index < Rows - 1; ++row_index)
                {
                    os << "\t{ ";

                    for (size_type column_index = 0; column_index < Columns - 1; ++column_index)
                        os << getElement(row_index, column_index) << ", ";

                    os << getElement(row_index, Columns - 1) << " },\n";
                }

                os << "\t{ ";

                for (size_type column_index = 0; column_index < Columns - 1; ++column_index)
                    os << getElement(Rows - 1, column_index) << ", ";

                os << getElement(Rows - 1, Columns - 1) << " }\n}";
            }
        }
    };

    ///////////////////////////////////////////////////////////////////////////////////////////
    //                                  Helper Functions                                     //
    ///////////////////////////////////////////////////////////////////////////////////////////

    // Returns the determinant of the 2x2 TMatrixStatic formed as
    // {  a,  b  }
    // {  c,  d  }
    template <arithmetic T>
    constexpr T calculate_determinant(T a, T b, T c, T d) noexcept
    {
        return (a * d) - (b * c);
    }

    // Returns the determinant of the 2x2 TMatrixStatic.
    template <arithmetic T>
    constexpr T calculate_determinant(const TMatrixStatic<T, 2, 2>& M) noexcept
    {
        return (M(0, 0) * M(1, 1)) - (M(1, 0) * M(0, 1));
    }

    // Returns the determinant of the 3x3 TMatrixStatic.
    template <arithmetic T>
    constexpr T calculate_determinant(const TMatrixStatic<T, 3, 3>& M) noexcept
    {
        T A = M(0, 0) * calculate_determinant(M(1, 1), M(1, 2), M(2, 1), M(2, 2));
        T B = M(0, 1) * calculate_determinant(M(1, 0), M(1, 2), M(2, 0), M(2, 2));
        T C = M(0, 2) * calculate_determinant(M(1, 0), M(1, 1), M(2, 0), M(2, 1));

        return A - B + C;
    }

    // Returns the determinant of the 4x4 TMatrixStatic.
    template <arithmetic T>
    constexpr T calculate_determinant(const TMatrixStatic<T, 4, 4>& M)
    {
        TMatrixStatic<T, 3, 3> A =
        {
            { M(1, 1), M(1, 2), M(1, 3) },
            { M(2, 1), M(2, 2), M(2, 3) },
            { M(3, 1), M(3, 2), M(3, 3) }
        };

        TMatrixStatic<T, 3, 3> B =
        {
            { M(1, 0), M(1, 2), M(1, 3) },
            { M(2, 0), M(2, 2), M(2, 3) },
            { M(3, 0), M(3, 2), M(3, 3) }
        };

        TMatrixStatic<T, 3, 3> C =
        {
            { M(1, 0), M(1, 1), M(1, 3) },
            { M(2, 0), M(2, 1), M(2, 3) },
            { M(3, 0), M(3, 1), M(3, 3) }
        };

        TMatrixStatic<T, 3, 3> D =
        {
            { M(1, 0), M(1, 1), M(1, 2) },
            { M(2, 0), M(2, 1), M(2, 2) },
            { M(3, 0), M(3, 1), M(3, 2) }
        };

        return M(0, 0) * calculate_determinant(A) - M(0, 1) * calculate_determinant(B) + M(0, 2) * calculate_determinant(C) - M(0, 3) * calculate_determinant(D);
    }

    // Adds the two given TMatrixStatic objects and returns the result.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    constexpr TMatrixStatic<T, Rows, Columns> add(const TMatrixStatic<T, Rows, Columns>& A, const TMatrixStatic<T, Rows, Columns>& B)
    {
        TMatrixStatic<T, Rows, Columns> C(A);

        for (std::size_t i = 0; i <= Rows * Columns; ++i)
            C[i] += B[i];

        return C;
    }

    // Adds the given TMatrixStatic A onto the given TMatrixStatic B and returns B. 
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    constexpr TMatrixStatic<T, Rows, Columns>& addTo(const TMatrixStatic<T, Rows, Columns>& A, TMatrixStatic<T, Rows, Columns>& B)
    {
        for (std::size_t i = 0; i <= Rows * Columns; ++i)
            B[i] += A[i];

        return B;
    }

    // Subtracts the given TMatrixStatic B from the given TMatrixStatic A and returns the result.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    constexpr TMatrixStatic<T, Rows, Columns> subtract(const TMatrixStatic<T, Rows, Columns>& A, const TMatrixStatic<T, Rows, Columns>& B)
    {
        TMatrixStatic<T, Rows, Columns> C(A);

        for (std::size_t i = 0; i <= Rows * Columns; ++i)
            C[i] -= B[i];

        return C;
    }

    // Subtracts the given TMatrixStatic A from the given TMatrixStatic B and returns B.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    constexpr TMatrixStatic<T, Rows, Columns>& subtractFrom(const TMatrixStatic<T, Rows, Columns>& A, TMatrixStatic<T, Rows, Columns>& B)
    {
        for (std::size_t i = 0; i <= Rows * Columns; ++i)
            B[i] -= A[i];

        return B;
    }

    // Multiplies every element of the given TMatrixStatic A by the given scalar value B and returns the result.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    constexpr TMatrixStatic<T, Rows, Columns> multiply(const TMatrixStatic<T, Rows, Columns>& A, U B)
    {
        TMatrixStatic<T, Rows, Columns> C(A);

        for (std::size_t i = 0; i <= Rows * Columns; ++i)
            C[i] *= static_cast<T>(B);

        return C;
    }

    // Multiplies every element of the given TMatrixStatic A by the given scalar value B and returns A.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns>& multiplyBy(TMatrixStatic<T, Rows, Columns>& A, U B)
    {
        for (std::size_t i = 0; i <= Rows * Columns; ++i)
            A[i] *= static_cast<T>(B);

        return A;
    }

    ///////////////////////////////////////////////////////////////////////////////////////////
    //                                 Operator Overloads                                    //
    ///////////////////////////////////////////////////////////////////////////////////////////

    // Overload of binary operator == 
    // Returns true if every element of TMatrixStatic A and TMatrixStatic B match.
    template <std::equality_comparable T, std::size_t Rows, std::size_t Columns>
    constexpr bool operator == (const TMatrixStatic<T, Rows, Columns>& A, const TMatrixStatic<T, Rows, Columns>& B) noexcept
    {
        for (std::size_t i = 0; i < Rows * Columns; ++i)
        {
            if (A[i] != B[i])
                return false;
        }

        return true;
    }

    // Overload of binary operator != 
    // Returns true if any element of TMatrixStatic A and TMatrixStatic B do not match.
    template <std::equality_comparable T, std::size_t Rows, std::size_t Columns>
    constexpr bool operator != (const TMatrixStatic<T, Rows, Columns>& A, const TMatrixStatic<T, Rows, Columns>& B) noexcept
    {
        for (std::size_t i(0); i < Rows * Columns; ++i)
        {
            if (A[i] != B[i])
                return true;
        }

        return false;
    }

    // Overload of unary operator -
    // Returns a negated copy of the given TMatrixStatic.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns> operator - (const TMatrixStatic<T, Rows, Columns>& A)
    {
        TMatrixStatic<T, Rows, Columns> M;

        for (std::size_t row_index(0); row_index < Rows; ++row_index)
        {
            for (std::size_t column_index(0); column_index < Columns; ++column_index)
                M(row_index, column_index) = A(row_index, column_index) * static_cast<T>(-1);
        }

        return M;
    }

    // Overload of binary operator +
    // Adds the two given TMatrixStatic objects and returns the result.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns> operator + (const TMatrixStatic<T, Rows, Columns>& A, const TMatrixStatic<T, Rows, Columns>& B)
    {
        TMatrixStatic<T, Rows, Columns> M;

        for (std::size_t row_index(0); row_index < Rows; ++row_index)
        {
            for (std::size_t column_index(0); column_index < Columns; ++column_index)
                M(row_index, column_index) = A(row_index, column_index) + B(row_index, column_index);
        }

        return M;
    }

    // Overload of binary operator -
    // Subtracts the given TMatrixStatic B from the given TMatrixStatic A and returns the result.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns> operator - (const TMatrixStatic<T, Rows, Columns>& A, const TMatrixStatic<T, Rows, Columns>& B)
    {
        TMatrixStatic<T, Columns, Rows> M;

        for (std::size_t row_index(0); row_index < Rows; ++row_index)
        {
            for (std::size_t column_index(0); column_index < Columns; ++column_index)
                M(row_index, column_index) = A(row_index, column_index) - B(row_index, column_index);
        }

        return M;
    }

    // Overload of binary operator *
    // Multiplies every element of the given TMatrixStatic by the given scalar value and returns the result.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns> operator * (const TMatrixStatic<T, Rows, Columns>& A, U scalar)
    {
        TMatrixStatic<T, Columns, Rows> M;

        for (std::size_t row_index(0); row_index < Rows; ++row_index)
        {
            for (std::size_t column_index(0); column_index < Columns; ++column_index)
                M(row_index, column_index) = A(row_index, column_index) * scalar;
        }

        return M;
    }

    // Overload of binary operator /
    // Divides every element of the given TMatrixStatic by the given scalar value and returns the result.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns> operator / (const TMatrixStatic<T, Rows, Columns>& A, U scalar)
    {
        TMatrixStatic<T, Columns, Rows> M;

        for (std::size_t row_index(0); row_index < Rows; ++row_index)
        {
            for (std::size_t column_index(0); column_index < Columns; ++column_index)
                M(row_index, column_index) = A(row_index, column_index) / scalar;
        }

        return M;
    }

    // Overload of binary operator +=
    // Adds the given TMatrixStatic B onto the given TMatrixStatic A and returns A.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns>& operator += (TMatrixStatic<T, Rows, Columns>& A, const TMatrixStatic<T, Rows, Columns>& B)
    {
        for (std::size_t row_index(0); row_index < Rows; ++row_index)
        {
            for (std::size_t column_index(0); column_index < Columns; ++column_index)
                A(row_index, column_index) += B(row_index, column_index);
        }

        return A;
    }

    // Overload of binary operator -=
    // Subtracts the given TMatrixStatic B from the given TMatrixStatic A and returns A.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns>& operator -= (TMatrixStatic<T, Rows, Columns>& A, const TMatrixStatic<T, Rows, Columns>& B)
    {
        for (std::size_t row_index(0); row_index < Rows; ++row_index)
        {
            for (std::size_t column_index(0); column_index < Columns; ++column_index)
                A(row_index, column_index) -= B(row_index, column_index);
        }

        return A;
    }

    // Overload of binary operator *=
    // Multiplies every element of the given TMatrixStatic A by the given scalar value and returns A.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns>& operator *= (TMatrixStatic<T, Rows, Columns>& M, U scalar)
    {
        for (std::size_t row_index(0); row_index < Rows; ++row_index)
        {
            for (std::size_t column_index(0); column_index < Columns; ++column_index)
                M(row_index, column_index) *= scalar;
        }

        return M;
    }

    // Overload of binary operator /=
    // Divides every element of the given TMatrixStatic A by the given scalar value and returns A.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    TMatrixStatic<T, Rows, Columns>& operator /= (TMatrixStatic<T, Rows, Columns>& M, U scalar)
    {
        for (std::size_t row_index(0); row_index < Rows; ++row_index)
        {
            for (std::size_t column_index(0); column_index < Columns; ++column_index)
                M(row_index, column_index) /= scalar;
        }

        return M;
    }

    // std::ostream output operator overload
    // Writes the given TMatrixStatic to the given output stream.
    // Writes an empty row if given an invalid index.
    template <std::semiregular T, std::size_t Rows, std::size_t Columns>
    std::ostream& operator << (std::ostream& os, const TMatrixStatic<T, Rows, Columns>& matrix)
    {
        matrix.outputMatrix(os);
        return os;
    }
}