/**
 * @file   AppGlobal.cpp
 * @brief  Definition der globalen Objekte aus AppGlobal.h.
 */
#include "AppGlobal.h"

namespace AppGlobal
{
    CContainer        gContainer;
    std::atomic<bool> gRunVar{true};
}
