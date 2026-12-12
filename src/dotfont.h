#pragma once
#include <string>
#include <vector>

namespace dotfont {
struct Dot { int col; int row; };
constexpr int kRows = 7;
int ColumnsFor(const std::wstring& text);
std::vector<Dot> LitDots(const std::wstring& text);
}
