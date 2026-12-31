#ifndef DSF_NETWORK_IONLINE_ERROR_LISTENER_H
#define DSF_NETWORK_IONLINE_ERROR_LISTENER_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

#include "common/IActiveLifeBehaviour.h"

// Shared global-namespace online error listener interface preserving VC9 COMDAT mangling.
class IOnlineErrorListener : public IActiveLifeBehaviour {
public:
    virtual bool OnError(int32_t errorCode) = 0;                      // +0x04
    virtual bool OnPreDialog(int32_t errorCode) = 0;                  // +0x08
    virtual bool SuppressesError(int32_t errorCode) { return false; } // +0x0C
};

DSF_LAYOUT_ASSERT(sizeof(IOnlineErrorListener) == 0x04, IOnlineErrorListener_size);

#endif // DSF_NETWORK_IONLINE_ERROR_LISTENER_H
