#include "header.h"

// 5x5 boolean matrix table for counts 1..16
// Each entry is row-major (top->bottom, left->right)
const bool maskLayoutTable[MAX_TOTAL_MASKS][5][5] = {
    // count = 1
    {
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,1,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0}
    },
    // count = 2
    {
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,1,0,1,0},
        {0,0,0,0,0},
        {0,0,0,0,0}
    },
    // count = 3
    {
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,1,1,1,0},
        {0,0,0,0,0},
        {0,0,0,0,0}
    },
    // count = 4
    {
        {0,0,0,0,0},
        {0,0,1,0,0},
        {0,1,0,1,0},
        {0,0,1,0,0},
        {0,0,0,0,0}
    },
    // count = 5
    {
        {0,0,0,0,0},
        {0,1,0,1,0},
        {0,0,1,0,0},
        {0,1,0,1,0},
        {0,0,0,0,0}
    },
    // count = 6
    {
        {0,0,0,0,0},
        {0,1,0,1,0},
        {1,0,0,0,1},
        {0,1,0,1,0},
        {0,0,0,0,0}
    },
    // count = 7
    {
        {0,0,0,0,0},
        {0,1,0,1,0},
        {1,0,1,0,1},
        {0,1,0,1,0},
        {0,0,0,0,0}
    },
    // count = 8
    {
        {0,0,0,0,0},
        {1,0,1,0,1},
        {0,1,0,1,0},
        {1,0,1,0,1},
        {0,0,0,0,0}
    },
    // count = 9
    {
        {0,0,0,0,0},
        {1,1,0,1,1},
        {0,0,1,0,0},
        {1,1,0,1,1},
        {0,0,0,0,0}
    },
    // count = 10
    {
        {0,0,0,0,0},
        {0,1,1,1,0},
        {1,1,0,1,1},
        {0,1,1,1,0},
        {0,0,0,0,0}
    },
    // count = 11
    {
        {0,0,0,0,0},
        {0,1,1,1,0},
        {1,1,1,1,1},
        {0,1,1,1,0},
        {0,0,0,0,0}
    },
    // count = 12
    {
        {0,0,1,0,0},
        {0,1,1,1,0},
        {1,1,0,1,1},
        {0,1,1,1,0},
        {0,0,1,0,0}
    },
    // count = 13
    {
        {1,0,0,0,1},
        {0,1,0,1,0},
        {1,1,1,1,1},
        {0,1,0,1,0},
        {1,0,0,0,1}
    },
    // count = 14
    {
        {0,1,0,1,0},
        {1,1,0,1,1},
        {1,0,0,0,1},
        {1,1,0,1,1},
        {0,1,0,1,0}
    }
};

// doesn't have any knights in it
const RoundConfig roundTable[MAX_ROUNDS] = {
    (RoundConfig){ .evilMaskCount = 1,  .nails = 2,     .totalMaskCount = 4,    .duration = 15          },
    (RoundConfig){ .evilMaskCount = 1,  .nails = 2,     .totalMaskCount = 6,    .duration = 15          },
    (RoundConfig){ .evilMaskCount = 1,  .nails = 2,     .totalMaskCount = 8,    .duration = 15          },
    (RoundConfig){ .evilMaskCount = 1,  .nails = 1,     .totalMaskCount = 10,    .duration = 10          },
    (RoundConfig){ .evilMaskCount = 1,  .nails = 1,     .totalMaskCount = 6,    .duration = 5           },
    (RoundConfig){ .evilMaskCount = 2,  .nails = 3,     .totalMaskCount = 8,    .duration = 20          },
    (RoundConfig){ .evilMaskCount = 2,  .nails = 3,     .totalMaskCount = 10,   .duration = 15          },
    (RoundConfig){ .evilMaskCount = 2,  .nails = 2,     .totalMaskCount = 12,   .duration = 15          },
    (RoundConfig){ .evilMaskCount = 2,  .nails = 2,     .totalMaskCount = 6,    .duration = 10          },
    (RoundConfig){ .evilMaskCount = 2,  .nails = 2,     .totalMaskCount = 10,   .duration = 10          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 4,     .totalMaskCount = 8,    .duration = 25          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 4,     .totalMaskCount = 10,   .duration = 20          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 3,     .totalMaskCount = 12,   .duration = 25          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 3,     .totalMaskCount = 8,    .duration = 20          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 3,     .totalMaskCount = 10,   .duration = 15          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 3,     .totalMaskCount = 12,   .duration = 10          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 3,     .totalMaskCount = 12,   .duration = 8          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 3,     .totalMaskCount = 12,   .duration = 7          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 3,     .totalMaskCount = 12,   .duration = 6          },
    (RoundConfig){ .evilMaskCount = 3,  .nails = 3,     .totalMaskCount = 12,   .duration = 5          },
};