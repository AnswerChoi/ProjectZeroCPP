#pragma once

namespace ProjectZeroReload
{
    inline constexpr float DurationSeconds = 2.0f;

    // Only AI keeps the template's automatic refill on the last round.
    constexpr int AfterShot(int Remaining, int Capacity, bool bPlayer)
    {
        if (Remaining <= 0) return 0;
        if (Remaining == 1 && !bPlayer) return Capacity;
        return Remaining - 1;
    }

    static_assert(AfterShot(30, 30, true) == 29);
    static_assert(AfterShot(1, 30, true) == 0);
    static_assert(AfterShot(0, 30, true) == 0);
    static_assert(AfterShot(1, 12, false) == 12);
}
