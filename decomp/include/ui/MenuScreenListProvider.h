#ifndef DSF_MENU_SCREEN_LIST_PROVIDER_H
#define DSF_MENU_SCREEN_LIST_PROVIDER_H

#include "common/dsf_base.h"

class MenuScreenDescriptor;

class MenuScreenListProvider {
public:
    virtual void VSlot00();                   // +0x00
    virtual void VSlot01();                   // +0x04
    virtual void Release();                   // +0x08 (slot 2)
    virtual void VSlot03();                   // +0x0C (slot 3)
    virtual MenuScreenDescriptor *GetFirst(); // +0x10 (slot 4)
};

DSF_LAYOUT_ASSERT(sizeof(MenuScreenListProvider) == 4, menu_screen_list_provider_size);
#endif
