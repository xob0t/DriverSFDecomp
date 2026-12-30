#ifndef DSF_LOCALE_PACKAGE_MANAGER_H
#define DSF_LOCALE_PACKAGE_MANAGER_H
#include "common/dsf_base.h"

struct AudioLocaleRequest {
    int32_t m_localeId;
    void *m_userData;
    void (__cdecl *m_callback)(void *);
};

DSF_LAYOUT_ASSERT(sizeof(AudioLocaleRequest) == 12, locale_request_size);
DSF_LAYOUT_ASSERT(offsetof(AudioLocaleRequest, m_userData) == 4, locale_request_data);
DSF_LAYOUT_ASSERT(offsetof(AudioLocaleRequest, m_callback) == 8, locale_request_callback);
class LocalePackageManager {
public:
    uint8_t m_pad_00[4];
    int32_t m_loadState;
    uint8_t m_pad_08[0x54];
    void *m_signalSemaphore;
    uint8_t m_pad_60[0x1C];
    bool8_t m_languageChanged;
    uint8_t m_pad_7D[3];
    AudioLocaleRequest m_activeRequest;
    AudioLocaleRequest m_pendingRequest;
    uint8_t m_pad_98[4];

    ~LocalePackageManager();
    void RequestPackage(int32_t chapterId, void (__cdecl *cb)(void *), void *userData);
    void RequestGlobalPackage(void (__cdecl *cb)(void *), void *userData);
    void SignalLanguageChanged();
};

DSF_LAYOUT_ASSERT(sizeof(LocalePackageManager) == 0x9C, lpm_size);
DSF_LAYOUT_ASSERT(offsetof(LocalePackageManager, m_signalSemaphore) == 0x5C, lpm_sem);
DSF_LAYOUT_ASSERT(offsetof(LocalePackageManager, m_languageChanged) == 0x7C, lpm_flag);

DSF_LAYOUT_ASSERT(offsetof(LocalePackageManager, m_loadState) == 4, locale_load_state);
DSF_LAYOUT_ASSERT(offsetof(LocalePackageManager, m_activeRequest) == 0x80, locale_active);
DSF_LAYOUT_ASSERT(offsetof(LocalePackageManager, m_pendingRequest) == 0x8C, locale_pending);

#endif
