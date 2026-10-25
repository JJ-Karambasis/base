#ifndef META_DEFINES_H
#define META_DEFINES_H

#define Meta(...)
#define Tags(...)

// C11 zero-fills with {0}. C++ {} value-initializes, so types with an initializer_list constructor stay empty.
#ifdef __cplusplus
#define META_ZERO_INIT {}
#else
#define META_ZERO_INIT {0}
#endif

#endif