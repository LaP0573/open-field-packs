// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
/* The light look's glyph lookup and display-only tone frequencies: an outside contributor's build_duck_skin.h
 * (their fork of open-field-packs' sidechain, their version 20), byte for byte below this comment. The glyphs themselves are vector paths
 * in the light look's pictures (the nodes scg..., the recipe's pictures); their shapes come from the
 * DejaVu fonts, under the Bitstream Vera licence, whose notice follows as the contributor's DEJAVU_NOTICE.txt carries
 * it for those shapes (its Files: * part; the part for the Debian packaging's own files, which the pack holds none of,
 * and the authors' mail addresses are left out).
 *
 * Upstream-Name: DejaVu fonts
 * Source: https://dejavu-fonts.github.io/
 *
 * Copyright: Copyright (c) 2003 by Bitstream, Inc. All Rights Reserved.
 *  Bitstream Vera is a trademark of Bitstream, Inc.
 *  DejaVu changes are in public domain.
 * License: bitstream-vera
 *  Permission is hereby granted, free of charge, to any person obtaining a copy
 *  of the fonts accompanying this license ("Fonts") and associated
 *  documentation files (the "Font Software"), to reproduce and distribute the
 *  Font Software, including without limitation the rights to use, copy, merge,
 *  publish, distribute, and/or sell copies of the Font Software, and to permit
 *  persons to whom the Font Software is furnished to do so, subject to the
 *  following conditions:
 *  .
 *  The above copyright and trademark notices and this permission notice shall
 *  be included in all copies of one or more of the Font Software typefaces.
 *  .
 *  The Font Software may be modified, altered, or added to, and in particular
 *  the designs of glyphs or characters in the Fonts may be modified and
 *  additional glyphs or characters may be added to the Fonts, only if the fonts
 *  are renamed to names not containing either the words "Bitstream" or the word
 *  "Vera".
 *  .
 *  This License becomes null and void to the extent applicable to Fonts or Font
 *  Software that has been modified and is distributed under the "Bitstream
 *  Vera" names.
 *  .
 *  The Font Software may be sold as part of a larger software package but no
 *  copy of one or more of the Font Software typefaces may be sold by itself.
 *  .
 *  THE FONT SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 *  OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT OF COPYRIGHT, PATENT,
 *  TRADEMARK, OR OTHER RIGHT. IN NO EVENT SHALL BITSTREAM OR THE GNOME
 *  FOUNDATION BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, INCLUDING
 *  ANY GENERAL, SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL DAMAGES,
 *  WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF
 *  THE USE OR INABILITY TO USE THE FONT SOFTWARE OR FROM OTHER DEALINGS IN THE
 *  FONT SOFTWARE.
 *  .
 *  Except as contained in this notice, the names of Gnome, the Gnome
 *  Foundation, and Bitstream Inc., shall not be used in advertising or
 *  otherwise to promote the sale, use or other dealings in this Font Software
 *  without prior written authorization from the Gnome Foundation or Bitstream
 *  Inc., respectively. For further information, contact: fonts at gnome dot
 *  org.
 */
// Vector glyph lookup and display-only tone frequencies.
static const char* const GLYPH_SETS[4][7] = {
    {"-012345678BO", "/123456789>EFY", "0123456789AFPd", "6>BTd", "12345678>Bd", "12345678B", ""},
    {"0123456789", "0123456789", "m", "ms", "s", "", ""},
    {"0123456789", "%0123456789", "%0123456789m", "%ms", "ms", "s", ""},
    {"123456789ILOS", "0123456789INU", "0123456789NT", "0123456789Hm", "Hmsz", "Hmsz", "sz"},
};
static const u16 TONE_HZ[100] = {30, 32, 34, 36, 38, 40, 42, 45, 47, 50, 53, 56, 59, 62, 66, 70, 74, 78, 83, 88, 93, 98, 104, 110, 116, 123, 130, 138, 146, 154, 163, 172, 183, 193, 204, 216, 229, 242, 256, 271, 287, 303, 321, 339, 359, 380, 402, 425, 450, 476, 504, 533, 564, 597, 632, 668, 707, 748, 791, 837, 886, 937, 992, 1049, 1110, 1175, 1243, 1315, 1391, 1472, 1558, 1648, 1744, 1845, 1952, 2065, 2185, 2312, 2446, 2588, 2738, 2897, 3066, 3244, 3432, 3631, 3842, 4065, 4301, 4550, 4814, 5094, 5390, 5702, 6033, 6384, 6754, 7146, 7561, 8000};
