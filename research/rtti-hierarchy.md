# Driver: San Francisco (`pc-1.04`) — MSVC RTTI Class Hierarchy & Virtual Dispatch Report

> Generated deterministically by `work/lanes/lane_c/analyze_rtti_engine.py` from `work/exports/rtti_vtables.jsonl`.
> All 850 vtable records are emitted with `status: "confirmed-static"` in `work/lanes/lane_c/vtables.jsonl`.

## 1. Key Architectural Finding: `/GR-` vs `/GR` Compilation Boundary

Demangling all **843 unique MSVC RTTI TypeDescriptors** (`850` RTTI-backed vtables + `47` TypeDescriptor-only base/abstract/non-polymorphic types; `0` demangle failures) reveals a sharp compiler-flag boundary in `Driver.exe` (`pc-1.04`, MSVC 9.0):

- **Core Ubisoft Reflections game engine code was compiled with `/GR-` (RTTI disabled).** Zero RTTI TypeDescriptors exist for core game classes (`Vehicle`, `Player`, `Zap`/`Shift`, `Engine`, `Felony`, `Mission`, `Spool`, `Physics`, `AI`, `Replay`, `Camera`). Core game classes still use C++ vtables (see Ghidra `ModlResourceWrapper_Vtable`, `UidlResourceWrapper_Vtable`), so non-RTTI vtables must be recovered via constructor `vptr` writes and `Engine` manager slots.
- **Statically linked middleware and Ubisoft Online/UI/DRM SDKs were compiled with `/GR` (RTTI enabled):**
  - **`Quazal::*`** (Ubisoft/Quazal Rendez-Vous & Net-Z multiplayer SDK)
  - **`Os::*` / `Os::Gator::*`** (Ubisoft Online Services — Gator/SOAP/UGC/Film Director/Account)
  - **`MmDk::*`** (Ubisoft MenuMaker Development Kit — UI/HUD scenes, timelines, buttons, animation envelopes)
  - **`mg::*`** & **`protection::*`** (Ubisoft Orbit DRM / Uplay launcher IPC & protection listeners)
  - **`AK::*` / `CAk*` / `IAk*` / `AkAudioSynthesisInput::*`** (Audiokinetic Wwise audio engine & DSP plugins)
  - **`Gear::*`** (Ubisoft Gear threading/local-storage library) and **MSVC 9.0 `std::*` / `stdext::*` CRT/STL**

## 2. Summary Statistics

| Metric | Count |
|---|---:|
| RTTI-backed vtables (`vtables.jsonl`) | 850 |
| Unique RTTI TypeDescriptors (classes + structs) | 843 |
| TypeDescriptor-only records (no vtable; non-polymorphic/empty bases) | 47 |
| Total virtual function slots across 850 vtables | 7853 |
| Pure virtual (`__purecall`) slots | 517 |
| Abstract vtables (`purecall_count > 0`) | 92 |
| Classes with multiple vtables (multiple inheritance) | 30 |
| Secondary subobject vtables (`subobject_offset > 0`) | 55 |
| `vptr_writers` inside vtable slots (deleting destructors) | 290 |
| `vptr_writers` outside vtable slots (constructors / non-virtual dtors) | 1940 |

## 3. Subsystem & Namespace Breakdown

| Subsystem | Unique Classes | Vtables | Primary Namespaces |
|---|---:|---:|---|
| Network/Quazal | 499 | 479 | `<global>`, `Quazal` |
| UI/MenuMaker | 137 | 137 | `MmDk` |
| OnlineServices/Gator | 88 | 139 | `Os` |
| DRM/OrbitClient | 45 | 41 | `mg` |
| Audio/Wwise | 40 | 29 | `<global>`, `AK`, `AkAudioSynthesisInput` |
| CRT/STL | 23 | 20 | `<global>`, `std`, `stdext` |
| DRM/Protection | 7 | 5 | `protection` |
| Core/Gear | 4 | 0 | `Gear` |

### Namespace Counts

| Namespace | Unique Classes | Vtables | TD-Only |
|---|---:|---:|---:|
| `Quazal` | 498 | 478 | 21 |
| `MmDk` | 137 | 137 | 0 |
| `Os` | 88 | 139 | 0 |
| `mg` | 45 | 41 | 6 |
| `<global>` | 35 | 27 | 8 |
| `std` | 20 | 17 | 3 |
| `protection` | 7 | 5 | 2 |
| `AK` | 5 | 2 | 3 |
| `Gear` | 4 | 0 | 4 |
| `AkAudioSynthesisInput` | 2 | 2 | 0 |
| `stdext` | 2 | 2 | 0 |

## 4. Top Inheritance Hierarchies

Reconstructed via exact transitive reduction of MSVC `RTTIBaseClassArray` descriptors (`[+offset]` denotes non-zero subobject displacement in multiple inheritance).

| Root Base Class | Total Derived Classes | Subsystem |
|---|---:|---|
| `Quazal::RootObject` | 456 | Network/Quazal |
| `MmDk::CEmptyVirtualClass` | 127 | UI/MenuMaker |
| `Os::SharedPointable` | 36 | OnlineServices/Gator |
| `Os::Task` | 24 | OnlineServices/Gator |
| `Quazal::VirtualRootObject` | 16 | Network/Quazal |
| `Os::Gator::SOAPSessionListener` | 13 | OnlineServices/Gator |
| `AK::IAkPlugin` | 12 | Audio/Wwise |
| `AK::IAkPluginParam` | 11 | Audio/Wwise |
| `AK::IAkRTPCSubscriber` | 11 | Audio/Wwise |
| `Os::TaskListener` | 11 | OnlineServices/Gator |
| `Os::Gator::FileInfoListener` | 8 | OnlineServices/Gator |
| `AK::IAkEffectPlugin` | 7 | Audio/Wwise |
| `stdext::exception` | 6 | CRT/STL |
| `mg::common::Thread` | 5 | DRM/OrbitClient |
| `AK::IAkSourcePlugin` | 4 | Audio/Wwise |
| `Os::Gator::FileInfoTransferCommon` | 4 | OnlineServices/Gator |
| `protection::listeners::BaseListener` | 4 | DRM/Protection |
| `MmDk::IArea` | 3 | UI/MenuMaker |

### Tree: `Quazal::RootObject` (456 derived classes)

```text
Quazal::RootObject (TD-only)
|-- Quazal::AccountManagementCommand [+4] (2 slots)
|   `-- Quazal::GuestCreateAccountCommand (2 slots)
|       `-- Quazal::GuestCustomCreateAccountCommand (2 slots)
|-- Quazal::CallPolicy [+4] (3 slots)
|   `-- Quazal::SingleThreadCallPolicy (3 slots)
|-- Quazal::CallbackRoot [+4] (3 slots)
|   |-- Quazal::Callback<class Quazal::SessionDiscoveryTable,unsigned int> (3 slots)
|   `-- Quazal::Callback<class Quazal::StepSequenceJob,class Quazal::StepSequenceJob::Step *> (3 slots)
|-- Quazal::ChecksumAlgorithm [+4] (4 slots)
|   |-- Quazal::KeyedChecksumAlgorithm (5 slots)
|   |   `-- Quazal::HMACChecksum (1 slots)
|   `-- Quazal::MD5Checksum (4 slots)
|-- Quazal::ConnectivityTester [+4] (2 slots)
|   `-- Quazal::DefaultConnectivityTester (2 slots)
|-- Quazal::CreateDuplicaProcess [+4] (1 slots)
|-- Quazal::DDLDeclarations [+4] (2 slots)
|   |-- Quazal::AccountManagementServiceDDLDeclarations (2 slots)
|   |-- Quazal::AuthenticationFoundationDDLDeclarations (2 slots)
|   |-- Quazal::DOCoreDDLDeclarations (2 slots)
|   |-- Quazal::DupSpaceExtDDLDeclarations (2 slots)
|   |-- Quazal::FriendsServiceDDLDeclarations (2 slots)
|   |-- Quazal::GameSessionAdminServiceDDLDeclarations (2 slots)
|   |-- Quazal::GameSessionServiceDDLDeclarations (2 slots)
|   |-- Quazal::HealthServiceDDLDeclarations (2 slots)
|   |-- Quazal::LocalizationServiceDDLDeclarations (2 slots)
|   |-- Quazal::MatchMakingServiceDDLDeclarations (2 slots)
|   `-- ... (+13 more derived classes)
|-- Quazal::DOClass [+4] (26 slots)
|   `-- Quazal::DOClassTemplate<class Quazal::_DO_RootDO,class Quazal::DOClass> (26 slots)
|       `-- Quazal::_DOC_RootDO (26 slots)
|           `-- ... (6 derived classes)
|-- Quazal::DataSet [+4] (2 slots)
|   |-- Quazal::DefaultCellParameter (2 slots)
|   |-- Quazal::Range (2 slots)
|   |-- Quazal::SessionInfo (2 slots)
|   |-- Quazal::SessionState (2 slots)
|   |-- Quazal::SharedSessionDescription (2 slots)
|   |-- Quazal::StationInfo (2 slots)
|   |-- Quazal::StationState (2 slots)
|   |-- Quazal::UserDefinedState (2 slots)
|   |-- Quazal::_DS_ConnectionInfo (2 slots)
|   |   `-- Quazal::ConnectionInfo (2 slots)
|   `-- Quazal::_DS_StationIdentification (2 slots)
|       `-- Quazal::StationIdentification (2 slots)
|-- Quazal::EmulationDevice [+4] (2 slots)
|   |-- Quazal::InputEmulationDevice (2 slots)
|   `-- Quazal::OutputEmulationDevice (2 slots)
`-- ... (+97 more derived classes)
```

### Tree: `MmDk::CEmptyVirtualClass` (127 derived classes)

```text
MmDk::CEmptyVirtualClass (2 slots)
|-- MmDk::CAnimEnvelope (13 slots)
|   |-- MmDk::CAnimEnvelopeExpression (13 slots)
|   |-- MmDk::CAnimEnvelopeFloat (13 slots)
|   |-- MmDk::CAnimEnvelopeGotoFrame (13 slots)
|   |-- MmDk::CAnimEnvelopeInteger (13 slots)
|   |-- MmDk::CAnimEnvelopeQuaternion (13 slots)
|   `-- MmDk::CAnimEnvelopeString (13 slots)
|-- MmDk::CChannelAnimator (7 slots)
|   `-- MmDk::CChannelAnimatorBasedOnEnveloppe (8 slots)
|       |-- MmDk::CChannelAnimatorExpression (8 slots)
|       |-- MmDk::CChannelAnimatorGotoFrame (8 slots)
|       |-- MmDk::CChannelAnimatorInt (8 slots)
|       |-- MmDk::CChannelAnimatorQuaternion (8 slots)
|       |-- MmDk::CChannelAnimatorSingleValue (8 slots)
|       `-- MmDk::CChannelAnimatorString (8 slots)
|-- MmDk::CChannelQuaternionData (8 slots)
|   `-- MmDk::CChannelQuaternionEulerData (8 slots)
|-- MmDk::CDynamicChannel (8 slots)
|   |-- MmDk::CDynamicChannel_Expression (8 slots)
|   `-- MmDk::CDynamicChannel_ObjectData (8 slots)
|       `-- MmDk::CDynamicChannel_ObjectWorldData (8 slots)
|-- MmDk::CExpressionItem (3 slots)
|   |-- MmDk::CExpressionItemEnd (3 slots)
|   |-- MmDk::CExpressionItemGoto (3 slots)
|   |-- MmDk::CExpressionItemIf (3 slots)
|   |-- MmDk::CExpressionItemStd (3 slots)
|   `-- MmDk::CExpressionItemSwitch (3 slots)
|-- MmDk::CKeyBase (10 slots)
|   |-- MmDk::CKeyExpression (10 slots)
|   |-- MmDk::CKeyFloat (10 slots)
|   |-- MmDk::CKeyInteger (10 slots)
|   |   `-- MmDk::CKeyGotoFrame (10 slots)
|   |-- MmDk::CKeyQuaternion (17 slots)
|   |   `-- MmDk::CKeyQuaternionEuler (17 slots)
|   `-- MmDk::CKeyString (10 slots)
|-- MmDk::CMenu (3 slots)
|-- MmDk::CMenuCB (4 slots)
|-- MmDk::CNameV (2 slots)
|   |-- MmDk::CButton (2 slots)
|   |   |-- MmDk::CButtonMKey (2 slots)
|   |   |-- MmDk::CbuttonBackPage (2 slots)
|   |   |-- MmDk::CbuttonChgZone (2 slots)
|   |   |-- MmDk::CbuttonPage (2 slots)
|   |   |-- MmDk::CbuttonSlider (2 slots)
|   |   `-- MmDk::CbuttonTxtInput (2 slots)
|   |-- MmDk::CObjectBase (46 slots)
|   |   |-- MmDk::CObjectCursor (46 slots)
|   |   |-- MmDk::CObjectEmpty2D (49 slots)
|   |   |   `-- ... (3 derived classes)
|   |   |-- MmDk::CObjectEmpty3D (57 slots)
|   |   |   `-- ... (4 derived classes)
|   |   |-- MmDk::CObjectMenuCtrl (46 slots)
|   |   |-- MmDk::CObjectResource (46 slots)
|   |   |-- MmDk::CObjectSceneCtrl (46 slots)
|   |   `-- MmDk::CObjectSound (47 slots)
|   |-- MmDk::CResDataBaseList (2 slots)
|   |   |-- MmDk::CResDataBaseBool (2 slots)
|   |   |-- MmDk::CResDataBaseColor (2 slots)
|   |   |-- MmDk::CResDataBaseFloat (2 slots)
|   |   |-- MmDk::CResDataBaseInteger (2 slots)
|   |   |-- MmDk::CResDataBasePath (2 slots)
|   |   `-- MmDk::CResDataBaseTexture (2 slots)
|   |-- MmDk::IResNode (4 slots)
|   `-- MmDk::ITexture (6 slots)
|-- MmDk::CObjectList::CNodeRef (2 slots)
|   `-- MmDk::CObjectList::CNode (3 slots)
`-- ... (+6 more derived classes)
```

### Tree: `Os::SharedPointable` (36 derived classes)

```text
Os::SharedPointable (2 slots)
|-- Os::ByteBuffer (2 slots)
|-- Os::Entity (2 slots)
|   `-- Os::User (2 slots)
|       `-- Os::Gator::AccountUserInternal (2 slots)
|-- Os::Gator::Account (4 slots)
|   `-- Os::Gator::AccountInternal (4 slots)
|-- Os::Gator::Configuration (4 slots)
|   `-- Os::Gator::ConfigurationInternal (5 slots)
|-- Os::Gator::FieldDefinition (2 slots)
|-- Os::Gator::FileInfo (18 slots)
|   `-- Os::Gator::FileInfoInternal (18 slots)
|-- Os::Gator::GatorService (8 slots)
|   `-- Os::Gator::GatorServiceInternal (8 slots)
|-- Os::Gator::GatorSoapSession (2 slots)
|-- Os::Gator::Query (6 slots)
|   `-- Os::Gator::QueryInternal (6 slots)
|-- Os::Gator::QueryDefinition (2 slots)
`-- ... (+5 more derived classes)
```

### Tree: `Os::Task` (24 derived classes)

```text
Os::Task (8 slots)
|-- Os::CoreTaskGetGameConnectSettings (8 slots)
|-- Os::CoreTaskResolveHostName (9 slots)
|-- Os::CoreTaskUpdateNetworkInformation (8 slots)
|-- Os::EventTask (8 slots)
|-- Os::Gator::FileInfoBaseTask (11 slots)
|   |-- Os::Gator::FileInfoGenerateUniqueIdTask (11 slots)
|   |-- Os::Gator::FileInfoGetCompleteInfoTask (11 slots)
|   |-- Os::Gator::FileInfoRateTask (11 slots)
|   |-- Os::Gator::FileInfoRemoveTask (11 slots)
|   |-- Os::Gator::FileInfoUpdateInfoTask (11 slots)
|   `-- Os::Gator::FileInfoUploadTask (11 slots)
|       `-- Os::Gator::FileInfoUploadThreadTask (11 slots)
|-- Os::Gator::FileInfoDownloadTask (13 slots)
|   `-- Os::Gator::FileInfoDownloadThreadedTask (13 slots)
|-- Os::Gator::GatorServiceCreateTask (8 slots)
|-- Os::Gator::GatorServiceGetSlotInfoTask (8 slots)
|-- Os::Gator::GatorServiceSearchTask (8 slots)
|-- Os::Gator::LoginPlayerTask (8 slots)
`-- ... (+5 more derived classes)
```

### Tree: `Quazal::VirtualRootObject` (16 derived classes)

```text
Quazal::VirtualRootObject (1 slots)
`-- Quazal::StateMachine (1 slots)
    `-- Quazal::DuplicatedObject (18 slots)
        `-- Quazal::_DO_RootDO (18 slots)
            `-- ... (1 derived classes)
```

### Tree: `Os::Gator::SOAPSessionListener` (13 derived classes)

```text
Os::Gator::SOAPSessionListener (5 slots)
|-- Os::Gator::FileInfoBaseTask [+4] (11 slots)
|   |-- Os::Gator::FileInfoGenerateUniqueIdTask (11 slots)
|   |-- Os::Gator::FileInfoGetCompleteInfoTask (11 slots)
|   |-- Os::Gator::FileInfoRateTask (11 slots)
|   |-- Os::Gator::FileInfoRemoveTask (11 slots)
|   |-- Os::Gator::FileInfoUpdateInfoTask (11 slots)
|   `-- Os::Gator::FileInfoUploadTask (11 slots)
|       `-- Os::Gator::FileInfoUploadThreadTask (11 slots)
|-- Os::Gator::GatorServiceGetSlotInfoTask [+4] (8 slots)
|-- Os::Gator::GatorServiceSearchTask [+4] (8 slots)
|-- Os::Gator::SOAPConfigServiceTask [+4] (10 slots)
|-- Os::Gator::GatorServiceCreateTask [+8] (8 slots)
`-- Os::Gator::LoginPlayerTask [+8] (8 slots)
```

### Tree: `AK::IAkPlugin` (12 derived classes)

```text
AK::IAkPlugin (5 slots)
|-- AkAudioSynthesisInput::CAkFXSrcAudioInput (9 slots)
|-- CAkCompressorFX (6 slots)
|-- CAkDelayFX (6 slots)
|-- CAkFDNReverbFX (6 slots)
|-- CAkFXSrcAudioInput (9 slots)
|-- CAkFXSrcSine (9 slots)
|-- CAkParametricEQFX (6 slots)
|-- CAkPeakLimiterFX (6 slots)
|-- CAkRoomVerbFX (6 slots)
|-- CAkToneGen (9 slots)
`-- ... (+2 more derived classes)
```

### Tree: `AK::IAkPluginParam` (11 derived classes)

```text
AK::IAkPluginParam (TD-only)
|-- AkAudioSynthesisInput::CAkFxSrcAudioInputParams (6 slots)
|-- CAkCompressorFXParams (6 slots)
|-- CAkDelayFXParams (6 slots)
|-- CAkFDNReverbFXParams (6 slots)
|-- CAkFxSrcAudioInputParams (6 slots)
|-- CAkFxSrcSineParams (6 slots)
|-- CAkParameterEQFXParams (6 slots)
|-- CAkPeakLimiterFXParams (6 slots)
|-- CAkRoomVerbFXParams (6 slots)
|-- CAkToneGenParams (6 slots)
`-- ... (+1 more derived classes)
```

## 5. Multiple Inheritance & Secondary Subobject Vtables

**30 classes** emit multiple vtables (**55 secondary vtables** with `subobject_offset > 0`), concentrated in `Os::Gator::*` / `Os::*` (multi-listener async tasks), `mg::*` (Orbit IPC), `Quazal::DefaultConnectivityTester`, and `std::basic_ostream`.

| Class | Vtable Count | Subobject Offsets (Hex) | Primary Vtable VA | Slots (Total) |
|---|---:|---|---|---:|
| `Os::Gator::FileInfoUploadTask` | 5 | +0x0, +0x4, +0x8, +0x28, +0x48 | `0x00E92D14` | 30 |
| `Os::Gator::FileInfoUploadThreadTask` | 5 | +0x0, +0x4, +0x8, +0x28, +0x48 | `0x00E92DA0` | 30 |
| `Os::Gator::AccountInternal` | 4 | +0x0, +0x8, +0x58, +0x5C | `0x00E91C78` | 11 |
| `Os::Gator::GatorServiceCreateTask` | 4 | +0x0, +0x4, +0x8, +0xC | `0x00E91EB4` | 22 |
| `Os::CoreTaskGetGameConnectSettings` | 3 | +0x0, +0x4, +0x8 | `0x00E919C8` | 17 |
| `Os::Gator::FileInfoBaseTask` | 3 | +0x0, +0x4, +0x8 | `0x00E92B34` | 27 |
| `Os::Gator::FileInfoDownloadTask` | 3 | +0x0, +0x4, +0x8 | `0x00E95054` | 16 |
| `Os::Gator::FileInfoDownloadThreadedTask` | 3 | +0x0, +0x4, +0x8 | `0x00E950A0` | 16 |
| `Os::Gator::FileInfoGenerateUniqueIdTask` | 3 | +0x0, +0x4, +0x8 | `0x00E92C10` | 27 |
| `Os::Gator::FileInfoGetCompleteInfoTask` | 3 | +0x0, +0x4, +0x8 | `0x00E92F08` | 27 |
| `Os::Gator::FileInfoInternal` | 3 | +0x0, +0x8, +0x4C | `0x00E92F4C` | 21 |
| `Os::Gator::FileInfoRateTask` | 3 | +0x0, +0x4, +0x8 | `0x00E92E90` | 27 |
| `Os::Gator::FileInfoRemoveTask` | 3 | +0x0, +0x4, +0x8 | `0x00E92C88` | 27 |
| `Os::Gator::FileInfoUpdateInfoTask` | 3 | +0x0, +0x4, +0x8 | `0x00E92E18` | 27 |
| `Os::Gator::GatorServiceInternal` | 3 | +0x0, +0x8, +0x4C | `0x00E91FA0` | 11 |
| `Os::Gator::LoginPlayerTask` | 3 | +0x0, +0x4, +0x8 | `0x00E91CF4` | 20 |
| `Os::Gator::SOAPSessionInternal` | 3 | +0x0, +0x8, +0x70 | `0x00E9267C` | 19 |
| `Os::HTTPConnection` | 3 | +0x0, +0x8, +0xC | `0x00E91B94` | 5 |
| `Os::CoreInternal` | 2 | +0x0, +0x44 | `0x00E91884` | 23 |
| `Os::CoreTaskResolveHostName` | 2 | +0x0, +0x4 | `0x00E917C4` | 14 |
| `Os::Gator::Account` | 2 | +0x0, +0x8 | `0x00E91C3C` | 5 |
| `Os::Gator::FileInfo` | 2 | +0x0, +0x8 | `0x00E92B7C` | 19 |
| `Os::Gator::GatorService` | 2 | +0x0, +0x8 | `0x00E91F60` | 9 |
| `Os::Gator::GatorServiceGetSlotInfoTask` | 2 | +0x0, +0x4 | `0x00E91F3C` | 13 |
| `Os::Gator::GatorServiceSearchTask` | 2 | +0x0, +0x4 | `0x00E91F00` | 13 |
| `Os::Gator::SOAPConfigServiceTask` | 2 | +0x0, +0x4 | `0x00E91E44` | 15 |
| `Os::Gator::SOAPSession` | 2 | +0x0, +0x8 | `0x00E92648` | 8 |
| `Quazal::DefaultConnectivityTester` | 2 | +0x0, +0x8 | `0x00E4C104` | 5 |
| `mg::serverbox::NamedPipe` | 2 | +0x0, +0x4 | `0x00E97BA8` | 7 |
| `mg::serverbox::NamedPipeConnection` | 2 | +0x0, +0x4 | `0x00E97970` | 15 |

## 6. Virtual Dispatch & Override Hotspots

### Largest Vtables (by Slot Count)

| Class | Vtable VA | Subobj | Slots | Purecalls | Direct Base | Writers |
|---|---|---:|---:|---:|---|---:|
| `MmDk::CResFont` | `0x00E868E4` | +0x0 | 88 | 0 | `MmDk::IResBase` | 6 |
| `MmDk::CResMesh2D` | `0x00E84D84` | +0x0 | 62 | 0 | `MmDk::IResBase` | 2 |
| `MmDk::CResLines` | `0x00E84F4C` | +0x0 | 58 | 0 | `MmDk::IResBase` | 2 |
| `MmDk::CObjectCamera` | `0x00E86B4C` | +0x0 | 58 | 0 | `MmDk::CObjectEmpty3D` | 3 |
| `MmDk::CObjectText3D` | `0x00E8C98C` | +0x0 | 58 | 0 | `MmDk::CObjectFrame3D` | 3 |
| `MmDk::CObjectSprite3D` | `0x00E8CC54` | +0x0 | 58 | 0 | `MmDk::CObjectFrame3D` | 3 |
| `MmDk::IDisplay` | `0x00E84544` | +0x0 | 57 | 35 | *(root)* | 2 |
| `MmDk::CObject3D` | `0x00E856DC` | +0x0 | 57 | 0 | `MmDk::CObjectFrame3D` | 3 |
| `MmDk::CObjectZone3D` | `0x00E8C274` | +0x0 | 57 | 0 | `MmDk::CObjectFrame2D` | 3 |
| `MmDk::CObjectEmpty3D` | `0x00E8C6A4` | +0x0 | 57 | 0 | `MmDk::CObjectBase` | 3 |
| `MmDk::CObjectFrame3D` | `0x00E8C794` | +0x0 | 57 | 0 | `MmDk::CObjectEmpty3D` | 3 |
| `MmDk::CObjectLight` | `0x00E8C89C` | +0x0 | 57 | 0 | `MmDk::CObjectEmpty3D` | 3 |
| `MmDk::CObjectLine3D` | `0x00E8CA7C` | +0x0 | 57 | 0 | `MmDk::CObjectFrame3D` | 3 |
| `MmDk::CObject2DConstraint` | `0x00E8CB64` | +0x0 | 57 | 0 | `MmDk::CObjectEmpty3D` | 3 |
| `MmDk::CObjectMouseZone3D` | `0x00E8CD44` | +0x0 | 57 | 0 | `MmDk::CObjectFrame3D` | 3 |
| `MmDk::CResVideo` | `0x00E851BC` | +0x0 | 53 | 0 | `MmDk::CResTextureBase` | 2 |
| `MmDk::CObjectText` | `0x00E8C184` | +0x0 | 52 | 0 | `MmDk::CObjectFrame2D` | 3 |
| `MmDk::CLocalize` | `0x00E84A6C` | +0x0 | 50 | 0 | `MmDk::IResText` | 2 |
| `MmDk::CObjectSprite` | `0x00E8C09C` | +0x0 | 50 | 0 | `MmDk::CObjectFrame2D` | 3 |
| `MmDk::CObjectMesh2D` | `0x00E8C35C` | +0x0 | 50 | 0 | `MmDk::CObjectFrame2D` | 3 |

### Most-Overridden Primary Base Classes

| Base Class | Total Slot Overrides Across Direct Children | Direct Children |
|---|---:|---:|
| `Quazal::PseudoGlobalVariableRoot` | 264 | 44 |
| `MmDk::CObjectBase` | 108 | 7 |
| `MmDk::CObjectFrame2D` | 101 | 5 |
| `MmDk::CObjectFrame3D` | 92 | 5 |
| `MmDk::IResBase` | 81 | 10 |
| `Quazal::DOOperation` | 77 | 8 |
| `MmDk::CObjectEmpty3D` | 66 | 4 |
| `Os::Task` | 66 | 15 |
| `AK::IAkPlugin` | 60 | 12 |
| `MmDk::CResTextureBase` | 58 | 5 |
| `Quazal::SystemComponent` | 57 | 9 |
| `MmDk::CObjectEmpty2D` | 56 | 3 |
| `Quazal::EndPoint` | 53 | 2 |
| `Quazal::ClientProtocol` | 43 | 15 |
| `MmDk::CAnimEnvelope` | 42 | 6 |

## 7. Key Domain Keyword Matches in RTTI

Matches for target game/engine domain keywords across all 843 demangled RTTI classes (illustrating that all RTTI hits belong to middleware SDKs rather than core Reflections game managers):

| Domain Group | Matching RTTI Classes | Representative Examples |
|---|---:|---|
| Network / Session / Match | 127 | `Os::CoreTaskUpdateNetworkInformation`, `Os::Gator::GatorSoapSession`, `Os::Gator::SOAPSession`, `Os::Gator::SOAPSessionCreateTask` |
| UI / Menu / Camera / Render | 59 | `MmDk::CAnimEnvelope`, `MmDk::CAnimEnvelopeExpression`, `MmDk::CAnimEnvelopeFloat`, `MmDk::CAnimEnvelopeGotoFrame` |
| Audio / Sound / Rumble | 47 | `AK::IAkEffectPlugin`, `AK::IAkPlugin`, `AK::IAkPluginParam`, `AK::IAkRTPCSubscriber` |
| Manager / Engine / Player | 20 | `Os::Gator::LoginPlayerTask`, `Quazal::ClientStreamManager`, `Quazal::ConnectionManager`, `Quazal::GlobalNotificationEventManager` |
| Core Game Terms (Vehicle/Zap/Shift/Felony/Mission/Physics/Spool/Replay) | 0 | *(none — compiled with `/GR-`)* |
