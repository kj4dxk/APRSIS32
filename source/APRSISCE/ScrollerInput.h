#pragma once

// RF Only describes the receiving port. A third-party frame received over
// radio still counts, even when the encapsulated station used APRS-IS.
static inline bool ScrollerAcceptsInput(bool showAll, bool rfOnly, bool noInternals,
                                       bool fromRF, bool internal, bool recovery)
{
    return !recovery && (showAll || ((!rfOnly || fromRF) && (!noInternals || !internal)));
}
