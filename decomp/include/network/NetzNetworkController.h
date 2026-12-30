#ifndef DSF_NETZ_NETWORK_CONTROLLER_H
#define DSF_NETZ_NETWORK_CONTROLLER_H
#include "common/dsf_base.h"
#include "network/ObjPtrHandle.h"
#include <stddef.h>
class NetObjectMgrBase;

struct NetObjMgrListLink {
    NetObjMgrListLink *m_prev; // +0x00
    NetObjMgrListLink *m_next; // +0x04
};

struct NetObjMgrListNode : public NetObjMgrListLink {
    ObjPtrHandle<NetObjectMgrBase> m_value; // +0x08
};

class NetReplicatedObject;
class NetMsgBase;

struct PlayerListenerLink {
    PlayerListenerLink *prev;
    PlayerListenerLink *next;
};

struct PlayerListenerNode : PlayerListenerLink {
    void *listener;
};

struct ObjectRecordLink {
    ObjectRecordLink *prev;
    ObjectRecordLink *next;
};

struct NetworkObjectRecord {
    uint8_t pad000[0x13C];
    int32_t network_handle;
    NetReplicatedObject *net_object;
};

struct ObjectRecordNode : ObjectRecordLink {
    NetworkObjectRecord record;
};

struct PendingSyncLink {
    PendingSyncLink *prev;
    PendingSyncLink *next;
};

struct PendingSyncNode : PendingSyncLink {
    int32_t handle;
    int32_t command;
};

DSF_LAYOUT_ASSERT(sizeof(PlayerListenerNode) == 12, player_listener_node_size);
DSF_LAYOUT_ASSERT(offsetof(PlayerListenerNode, listener) == 8, player_listener_value);
DSF_LAYOUT_ASSERT(offsetof(NetworkObjectRecord, network_handle) == 0x13C, record_handle_offset);
DSF_LAYOUT_ASSERT(offsetof(NetworkObjectRecord, net_object) == 0x140, record_object_offset);
DSF_LAYOUT_ASSERT(offsetof(ObjectRecordNode, record) == 8, record_node_value);
DSF_LAYOUT_ASSERT(offsetof(PendingSyncNode, handle) == 8, pending_sync_handle);
DSF_LAYOUT_ASSERT(offsetof(PendingSyncNode, command) == 12, pending_sync_command);

class NetworkController {
public:
    PlayerListenerNode *player_listener_pool_free;
    uint32_t listener_free_count;
    uint32_t listener_count;
    PlayerListenerNode listeners[4];
    PlayerListenerLink player_listener_list_head;
    uint8_t pad044[0xA50 - 0x44];
    PendingSyncLink sync_cmd_list_head;
    uint8_t m_pad_A58[0x20D84 - 0xA58];
    ObjectRecordLink object_record_list_head;
    NetObjMgrListNode *object_mgr_pool_free; // +0x20D8C
    uint32_t object_mgr_free_count;
    uint32_t object_mgr_active_count;
    NetObjMgrListNode object_mgr_nodes[20];
    NetObjMgrListLink object_mgr_list_head;   // +0x20E88

    void RegisterPlayerListener(void *listener);
    void UnregisterPlayerListener(void *listener);
    ObjPtrHandle<NetObjectMgrBase> FindObjectManagerByType(uint8_t tag);
    ObjPtrHandle<NetObjectMgrBase> FindObjectManagerByType(uint8_t tag) const;
    NetworkObjectRecord *FindObjectRecordByHandle(int32_t handle);
    int32_t *FindPendingSyncCmd(int32_t handle);
    void ResetObjectSeqOnWrap(int32_t handle, uint32_t);
    void RegisterObjectManager(ObjPtrHandle<NetObjectMgrBase> mgr);
    void UnregisterObjectManager(uint8_t typeTag);
    void UnregisterObjectByPointer(NetReplicatedObject *obj);
    void DestroyObjectImmediate(NetReplicatedObject *obj);
    void DestroyObjectQueued(NetReplicatedObject *obj);
    void MigrateSNOToLocal(int32_t snoId);
    void CreateLocalObject(uint8_t typeTag, NetReplicatedObject *obj, bool8_t flag);
    void DBGSendMSG(void *packet, uint32_t reliability, uint32_t targetPlayerId);
    void DBGSendMSG(NetMsgBase *msg, int32_t flags, uint8_t targetPlayerId);
    void DBGSendMSG(const void *msg, bool reliable, uint8_t targetPlayer);
};

DSF_LAYOUT_ASSERT(sizeof(NetObjMgrListLink) == 8, net_obj_link_size);
DSF_LAYOUT_ASSERT(offsetof(NetObjMgrListLink, m_prev) == 0, net_obj_prev);
DSF_LAYOUT_ASSERT(offsetof(NetObjMgrListLink, m_next) == 4, net_obj_next);
DSF_LAYOUT_ASSERT(sizeof(NetObjMgrListNode) == 0x0C, net_obj_node_size);
DSF_LAYOUT_ASSERT(offsetof(NetObjMgrListNode, m_value) == 8, net_obj_node_value);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, object_mgr_pool_free) == 0x20D8C, net_ctrl_mgrs);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, object_mgr_free_count) == 0x20D90, net_ctrl_mgr_free_count);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, object_mgr_active_count) == 0x20D94, net_ctrl_mgr_active_count);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, object_mgr_nodes) == 0x20D98, net_ctrl_mgr_nodes);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, object_mgr_list_head) == 0x20E88, net_ctrl_mgr_head);

DSF_LAYOUT_ASSERT(offsetof(NetworkController, player_listener_pool_free) == 0x0, NetworkController_player_listener_pool_free);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, listener_free_count) == 0x4, NetworkController_listener_free_count);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, listener_count) == 0x8, NetworkController_listener_count);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, listeners) == 0xC, NetworkController_listeners);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, player_listener_list_head) == 0x3C, NetworkController_player_listener_list_head);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, sync_cmd_list_head) == 0xA50, NetworkController_sync_cmd_list_head);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, object_record_list_head) == 0x20D84, NetworkController_object_record_list_head);

class NetZStationDO {
public:
    uint8_t pad00[0xA8];
    int32_t connection_state;
    int32_t previous_connection_state;
    bool8_t is_disconnected;

    bool IsActiveAndConnected();
};

class NetZMessageChannelDO {
public:
    uint8_t pad00[0x4B8];
    uint32_t clockSyncField0;
    uint32_t clockSyncField1;

    void SetPeerMetrics(int32_t first, int32_t second);
};

DSF_LAYOUT_ASSERT(offsetof(NetZStationDO, connection_state) == 0xA8, station_connection);
DSF_LAYOUT_ASSERT(offsetof(NetZStationDO, is_disconnected) == 0xB0, station_disconnected);
DSF_LAYOUT_ASSERT(offsetof(NetZMessageChannelDO, clockSyncField0) == 0x4B8, sync_first);
DSF_LAYOUT_ASSERT(offsetof(NetZMessageChannelDO, clockSyncField1) == 0x4BC, sync_second);

DSF_LAYOUT_ASSERT(sizeof(PlayerListenerLink) == 8, PlayerListenerLink_size);
DSF_LAYOUT_ASSERT(sizeof(PendingSyncLink) == 8, PendingSyncLink_size);
DSF_LAYOUT_ASSERT(sizeof(ObjectRecordLink) == 8, ObjectRecordLink_size);

#endif
