#pragma once

// Include exactly one localization: each file defines the same K_S_* macros, so including two of them
// redefines every string and floods the build with warnings. Ukrainian is the default language.
#if defined(LANG_EN)
#    include "localizations/lang_en.h"
#else
#    include "localizations/lang_uk.h"
#endif
