#ifndef DSF_NETWORK_ONLINE_PASS_MANAGER_H
#define DSF_NETWORK_ONLINE_PASS_MANAGER_H

class OnlinePassManager {
public:
    void CancelActiveCheck();
    void InvokeCallbackActivated(void *callbackFn);
};

#endif // DSF_NETWORK_ONLINE_PASS_MANAGER_H
