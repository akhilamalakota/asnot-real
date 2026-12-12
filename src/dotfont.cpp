#include "dotfont.h"

#include <array>

namespace {

struct Glyph { wchar_t ch; const char* rows[7]; };

const Glyph kGlyphs[] = {
    {L'0', {"01110", "10001", "10001", "10001", "10001", "10001", "01110"}},
    {L'1', {"00100", "01100", "00100", "00100", "00100", "00100", "01110"}},
    {L'2', {"01110", "10001", "00001", "00010", "00100", "01000", "11111"}},
    {L'3', {"11111", "00010", "00100", "00010", "00001", "10001", "01110"}},
    {L'4', {"00010", "00110", "01010", "10010", "11111", "00010", "00010"}},
    {L'5', {"11111", "10000", "11110", "00001", "00001", "10001", "01110"}},
    {L'6', {"00110", "01000", "10000", "11110", "10001", "10001", "01110"}},
    {L'7', {"11111", "00001", "00010", "00100", "01000", "01000", "01000"}},
    {L'8', {"01110", "10001", "10001", "01110", "10001", "10001", "01110"}},
    {L'9', {"01110", "10001", "10001", "01111", "00001", "00010", "01100"}},
    {L':', {"0", "0", "1", "0", "1", "0", "0"}},
    {L'%', {"11001", "11010", "00010", "00100", "01000", "01011", "10011"}},
    {L'-', {"000", "000", "000", "111", "000", "000", "000"}},
    {L' ', {"00", "00", "00", "00", "00", "00", "00"}},
    {L'°', {"010", "101", "010", "000", "000", "000", "000"}},
};

const char* const* Find(wchar_t ch) {
    for (const auto& g : kGlyphs) if (g.ch == ch) return g.rows;
    return nullptr;
}

int GlyphWidth(const char* const* rows) {
    int w = 0;
    for (const char* p = rows[0]; *p; ++p) ++w;
    return w;
}

}

namespace dotfont {

int ColumnsFor(const std::wstring& text) {
    int cols = 0;
    bool any = false;
    for (wchar_t c : text) {
        const char* const* g = Find(c);
        if (!g) continue;
        cols += GlyphWidth(g) + (any ? 1 : 0);
        any = true;
    }
    return cols;
}

std::vector<Dot> LitDots(const std::wstring& text) {
    std::vector<Dot> out;
    int x = 0;
    bool any = false;
    for (wchar_t c : text) {
        const char* const* g = Find(c);
        if (!g) continue;
        if (any) x += 1;
        int w = GlyphWidth(g);
        for (int r = 0; r < kRows; ++r) {
            for (int col = 0; col < w && g[r][col]; ++col) {
                if (g[r][col] == '1') out.push_back({x + col, r});
            }
        }
        x += w;
        any = true;
    }
    return out;
}

}


