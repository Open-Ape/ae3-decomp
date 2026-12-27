// Locale support -*- C++ -*-

// Copyright (C) 1997, 1998, 1999, 2000, 2001, 2002
// Free Software Foundation, Inc.
//
// This file is part of the GNU ISO C++ Library.  This library is free
// software; you can redistribute it and/or modify it under the
// terms of the GNU General Public License as published by the
// Free Software Foundation; either version 2, or (at your option)
// any later version.

// This library is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License along
// with this library; see the file COPYING.  If not, write to the Free
// Software Foundation, 59 Temple Place - Suite 330, Boston, MA 02111-1307,
// USA.

// As a special exception, you may use this file as part of a free software
// library without restriction.  Specifically, if other files instantiate
// templates or use macros or inline functions from this file, or you compile
// this file and link it with other files to produce an executable, this
// file does not by itself cause the resulting executable to be covered by
// the GNU General Public License.  This exception does not however
// invalidate any other reasons why the executable file might be covered by
// the GNU General Public License.

#include <locale>

namespace std {
typedef ostreambuf_iterator<char> output_iterator;

// The EE library calls these members out of line.
string numericGrouping(const numpunct<char>*)
    __asm__("_ZNKSt8numpunctIcE8groupingEv");
output_iterator insertInteger(const num_put<char>*, output_iterator, ios_base&, char, const char*, int)
    __asm__("_ZNKSt7num_putIcSt19ostreambuf_iteratorIcSt11char_traitsIcEEE9_M_insertES3_RSt8ios_basecPKci");

// num_put<char>::_M_widen_float from GCC 3.2, with the EE locale layout.
extern "C" output_iterator std_num_put_char_M_widen_float(const num_put<char>* facet, output_iterator out,
                                         ios_base& io, char fill, char* digits, int length)
{
    const locale loc = io.getloc();
    const ctype<char>& characterType = use_facet<ctype<char> >(loc);
    char* widened = static_cast<char*>(__builtin_alloca(length));
    char* grouped = static_cast<char*>(__builtin_alloca(length * 2));
    characterType.widen(digits, digits + length, widened);

    // Replace the decimal point.
    const char* point;
    const numpunct<char>& punctuation = use_facet<numpunct<char> >(loc);
    if (point = char_traits<char>::find(widened, length, characterType.widen('.')))
        widened[point - widened] = punctuation.decimal_point();

    const string grouping = numericGrouping(&punctuation);
    ios_base::fmtflags base = io.flags() & ios_base::basefield;
    if (grouping.size()) {
        char* end;
        int integerLength = point ? point - widened : length;
        end = __add_grouping(grouped, punctuation.thousands_sep(),
                             grouping.c_str(), grouping.c_str() + grouping.size(),
                             widened, widened + integerLength);
        int groupedLength = end - grouped;

        // Tack on the decimal part.
        if (point) {
            char_traits<char>::copy(end, point, length - integerLength);
            groupedLength += length - integerLength;
        }
        widened = grouped;
        length = groupedLength;
    }
    return insertInteger(facet, out, io, fill, widened, length);
}
}
