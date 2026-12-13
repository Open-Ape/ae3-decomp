// Stream buffer classes -*- C++ -*-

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

//
// ISO C++ 14882: 27.5  Stream buffers
//

#include <streambuf>

namespace std {

template<typename _CharT, typename _Traits>
void basic_streambuf<_CharT, _Traits>::_M_pback_destroy()
{
  if (_M_pback_init)
    {
      // Length _M_in_cur moved in the pback buffer.
      int_type __off_cur = _M_in_cur - _M_pback;

      // For in | out buffers, the end can be pushed back...
      int_type __off_end = 0;
      int_type __pback_len = _M_in_end - _M_pback;
      int_type __save_len = _M_pback_end_save - _M_buf;
      if (__pback_len > __save_len)
        __off_end = __pback_len - __save_len;

      this->setg(_M_buf, _M_pback_cur_save + __off_cur,
                 _M_pback_end_save + __off_end);
      _M_pback_cur_save = NULL;
      _M_pback_end_save = NULL;
      _M_pback_init = false;
    }
}

template void basic_streambuf<char>::_M_pback_create();
template void basic_streambuf<char>::setg(char*,char*,char*);
template void basic_streambuf<char>::_M_pback_destroy();
template void basic_streambuf<char>::_M_out_cur_move(off_type);
template streambuf::off_type basic_streambuf<char>::_M_out_buf_size();
template streamsize basic_streambuf<char>::xsgetn(char*, streamsize);
template streamsize basic_streambuf<char>::xsputn(const char*, streamsize);
}
