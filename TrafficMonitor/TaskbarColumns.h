#pragma once

#include <algorithm>
#include <vector>

namespace TaskbarColumns
{
    struct Item
    {
        int row_width, column_width;
        bool exclusive;
        const void* shared_border_group;
    };

    struct Cell
    {
        int left, top, right, bottom;
        bool full_column, triple;
    };

    struct Layout
    {
        int width, height;
        std::vector<Cell> cells;
    };

    inline Layout Arrange(const std::vector<Item>& items, int space, int margin, int regular_height, int triple_height)
    {
        // Use a common integer row height, leaving any rounding pixels outside.
        const int row_limit = triple_height > 0 ? 3 : 2;
        triple_height -= triple_height % 3;
        Layout layout{ space, regular_height, {} };
        layout.cells.reserve(items.size());
        for (size_t first = 0; first < items.size();)
        {
            int count = 1;
            int width = items[first].row_width;
            if (!items[first].exclusive)
            {
                while (count < row_limit && first + count < items.size() && !items[first + count].exclusive)
                {
                    width = (std::max)(width, items[first + count].row_width);
                    ++count;
                }
            }
            if (count == 1) width = items[first].column_width;
            if (count == 3) layout.height = triple_height;
            const int left = layout.width;
            const int right = left + width;
            const int height = count == 3 ? triple_height : regular_height;
            const auto group = items[first].shared_border_group;
            const bool shared = count == 2 && group && group == items[first + 1].shared_border_group;
            for (int i = 0; i < count; ++i)
            {
                int top = i * (height / count);
                int bottom = top + height / count;
                if (shared)
                    bottom = i == 0 ? height / 2 + 1 : height;
                else if (count == 2)
                {
                    const int offset = -margin / 2 + i * margin;
                    top += offset;
                    bottom += offset;
                }
                layout.cells.push_back({ left, top, right, bottom, count == 1, count == 3 });
            }
            layout.width = right + space;
            first += count;
        }

        // Keep Codex and short columns at their usual height, centered beside triples.
        if (layout.height != regular_height)
        {
            for (auto& cell : layout.cells)
            {
                if (cell.triple) continue;
                const int dy = (layout.height - regular_height) / 2;
                cell.top += dy;
                cell.bottom += dy;
            }
        }
        return layout;
    }
}
