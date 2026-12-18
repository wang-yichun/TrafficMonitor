// cl /EHsc /std:c++17 tests\TaskbarColumnsTests.cpp
#include "../TrafficMonitor/TaskbarColumns.h"
#include "../TrafficMonitor/TaskbarOrderKeys.h"
#include <cassert>
#include <iostream>

int main()
{
    using namespace TaskbarOrder;
    Keys installed = preferred;
    std::sort(installed.begin(), installed.end());
    do
    {
        Keys saved = installed;
        saved.insert(saved.begin() + 3, L"other");
        Migrate(saved);
        assert(saved.at(3) == L"other");
        saved.erase(saved.begin() + 3);
        assert(saved == preferred);
    } while (std::next_permutation(installed.begin(), installed.end()));

    Keys missing = preferred;
    missing.erase(missing.begin() + 2);
    assert(Merge(preferred, missing) == preferred);
    AddNewItems(missing, preferred);
    assert(missing == preferred);
    std::swap(missing[2], missing[4]);
    assert(Merge(preferred, missing) == missing);
    AddNewItems(missing, preferred);
    assert(missing[4] == preferred[2]);

    using namespace TaskbarColumns;
    const int group = 1;
    const Item codex{ 500, 500, true, nullptr };
    const Item work{ 165, 165, false, &group }, mini{ 185, 185, false, &group }, trae{ 120, 120, false, &group };
    const Item ten{ 108, 108, false, &group, 10, 4, 1, 2 };
    const Item six{ 105, 105, false, &group, 6, 4, 1, 2 };
    const auto fitted = Arrange({ ten, six }, 9, 0, 32, 0, 24);
    assert(fitted.cells[0].right - fitted.cells[0].left == 123);
    assert(fitted.cells[1].right == fitted.cells[0].right);
    assert(Arrange({ ten, six }, 9, 0, 32, 0).cells[0].right == 117);
    assert(FitSegments({ ten, six }, 0, 2, 108, 0) == 108);
    const Item narrow{ 12, 12, false, &group, 4, 4, 1, 3 };
    assert(FitSegments({ narrow }, 0, 1, 12, 8) == 19);
    for (int dpi : { 96, 120, 144, 192 })
    {
        const int regular = 32 * dpi / 96;
        const int triple = 42 * dpi / 96;
        const int bar = 48 * dpi / 96;
        const auto layout = Arrange({ codex, work, mini, trae }, 9, 0, regular, triple);
        assert(layout.width == 500 + 185 + 27);
        assert(layout.height == triple / 3 * 3 && bar - layout.height >= 2 * (3 * dpi / 96));
        assert(layout.cells.size() == 4 && layout.cells[0].full_column);
        assert(layout.cells[0].bottom - layout.cells[0].top == regular);
        assert(layout.cells[0].top == (layout.height - regular) / 2);
        for (int row = 0; row < 3; ++row)
        {
            const auto& cell = layout.cells[row + 1];
            assert(cell.left == 518 && cell.right == 703);
            assert(cell.top == row * (triple / 3) && cell.bottom == (row + 1) * (triple / 3));
            assert(!cell.full_column && cell.triple);
        }
        const auto pair = Arrange({ work, mini, trae }, 9, 0, regular, 0);
        assert(pair.height == regular && pair.cells[0].bottom == pair.cells[1].top + 1);
        assert(pair.cells[2].full_column && pair.cells[2].bottom == regular);
        const auto mixed = Arrange({ work, mini, codex, trae, work, mini, trae }, 9, 0, regular, triple);
        assert(mixed.cells[0].top == mixed.cells[2].top && mixed.cells[1].bottom == mixed.cells[2].bottom);
        assert(mixed.cells[6].full_column && mixed.cells[6].top == mixed.cells[2].top);
        assert(Arrange({ work, mini }, 9, 0, regular, triple).height == regular);
        std::cout << dpi << " DPI: height " << layout.height << ", row " << triple / 3 << "\n";
    }
}
