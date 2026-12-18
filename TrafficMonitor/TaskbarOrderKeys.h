#pragma once

#include <algorithm>
#include <string>
#include <vector>

namespace TaskbarOrder
{
    using Keys = std::vector<std::wstring>;

    // The old numeric order depends on DLL enumeration and the number of items
    // exported by each DLL. Only migrate these slots, leaving other items alone.
    inline const Keys preferred{
        L"CodexUsageQuota9", L"WorkBuddyCredits", L"MiniMaxCodeCNCredits", L"TraeCNCredits",
        L"QoderUsageQuota9", L"QoderCNUsageQuota", L"WorkBuddyInternationalCredits"
    };

    inline void Migrate(Keys& keys)
    {
        auto slot = keys.begin();
        for (const auto& id : preferred)
        {
            auto match = std::find(slot, keys.end(), id);
            if (match == keys.end()) continue;
            while (std::find(preferred.begin(), preferred.end(), *slot) == preferred.end()) ++slot;
            std::iter_swap(slot++, match);
        }
    }

    inline void AddNewItems(Keys& saved, const Keys& installed)
    {
        for (const auto& id : installed)
        {
            if (std::find(saved.begin(), saved.end(), id) != saved.end()) continue;
            auto position = saved.end();
            auto rank = std::find(preferred.begin(), preferred.end(), id);
            if (rank != preferred.end())
                position = std::find_if(saved.begin(), saved.end(), [rank](const auto& other) {
                    const auto candidate = std::find(preferred.begin(), preferred.end(), other);
                    return candidate != preferred.end() && candidate > rank;
                });
            saved.insert(position, id);
        }
    }

    // A temporarily disabled or missing plugin keeps its place through a save.
    inline Keys Merge(const Keys& saved, const Keys& active)
    {
        Keys result;
        auto next = active.begin();
        for (const auto& id : saved)
        {
            if (std::find(active.begin(), active.end(), id) == active.end()) result.push_back(id);
            else if (next != active.end()) result.push_back(*next++);
        }
        result.insert(result.end(), next, active.end());
        return result;
    }
}
