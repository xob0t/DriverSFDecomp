# MenuController page returns at `2e99a55`

Both confirmed `return` findings are cross-unit VC9 name mismatches. The [controller declarations](../decomp/include/ui/MmDkMenuController.h#L426) and both exported TU-15 definitions support `class MmDkPage *` as the common return spelling. The original page layout remains open, especially the first word.

| Caller and relocation VA → destination | Unresolved VC9 name | Exported provider at destination |
| --- | --- | --- |
| [Profile](../decomp/include/profile/ProfileExt.h#L96) · `0x005043F5` → [`0x006C9EA0`](../decomp/src/ui/mmdk_menu_controller.cpp#L237) | `?FindPage@MenuController@@QAEPAVMenuPage@@PBD@Z` | `?FindPage@MenuController@@QAEPAVMmDkPage@@PBD@Z` |
| [Dialog](../decomp/include/ui/UiFontDialog.h#L488) · `0x0072AD3E` → [`0x006CA340`](../decomp/src/ui/mmdk_menu_controller.cpp#L291) | `?GetCurrentPage@MenuController@@QBEPAUMenuPageDesc@@XZ` | `?GetCurrentPage@MenuController@@QBEPAVMmDkPage@@XZ` |

Within each pair, `__thiscall`, method qualifiers and parameters agree. Only the returned pointer's type differs (`PAV` class, `PAU` struct). CI reports `matched_va_mismatch` / `decoration` for both, each with 1/1 sites at one destination and `corroborated` support. Both v4 calls are `verified` against the function DB with a signature review and empty `providers` for the requested name. The [DB signatures](../symbols/functions.jsonl#L9600) at lines 9600 and 9606 use `void *` and cannot decide the pointee.

## What the callers require

- [ProfileManager::SetSavingIconVisible](../decomp/src/profile/profile_ext.cpp#L14) (`0x00504370`) null-checks the result for `"loading"` and calls `?SetElementVisible@MenuPage@@QAEXPBDH@Z` three times. Its fieldless `MenuPage` exposes only that method. All three sites target `0x00ABEBF0` (`address_only`, owner unknown). Changing the class would also change this method's decoration. Its provider and membership in `MmDkPage` remain unproved.
- `FindPage` returns null without a menu, otherwise forwards the result of `?FindPage@MmDkMenu@@QAEPAVMmDkPage@@PBD@Z` unchanged. The call at `0x006C9EA8`, two [frontend calls](../decomp/src/ui/frontend_singleplayer_hud.cpp#L54) and [one menu operations call](../decomp/src/ui/menu_controller_ops.cpp#L209) target `0x00AB83C0` (4/4, `address_only`). This separate middleware call remains `unproven` in v4.
- [ErrorMessageDialog::Close](../decomp/src/ui/ui_font_dialog.cpp#L659) (`0x0072ACF0`) reads `MenuPageDesc::m_name` at `+0` without a null check, compares it with the expected error screen via `_stricmp` and pops on equality. `GetCurrentPage() const` can return null when unloaded. Otherwise [transition state](../symbols/fields.jsonl#L488) at menu `+0x250` selects next (`+0x1BC`) for 1 or 4, active (`+0x1B8`) otherwise. [FindObject and FindTimeline](../decomp/src/ui/mmdk_menu_controller.cpp#L303) use that fallback as `MmDkPage *` and check it. The dialog's non-null precondition remains unverified.

## Layout limit

The [provider's page](../decomp/include/ui/MmDkMenuController.h#L290) leaves the first `0xC4` bytes opaque before the timeline manager. The [frontend](../decomp/include/ui/FrontendSingleplayerHud.h#L224) declares methods only. [Menu operations](../decomp/include/ui/MenuControllerOps.h#L263) and [multiplayer HUD](../decomp/include/ui/MultiplayerOnlineHud.h#L341) derive the page from polymorphic `MmDkObject`, implying a vptr where the dialog expects a string pointer. The ABI scan flags uncertain alignment/size pairs `1/1`, `4/180`, `4/200`, `4/292`. Establish the page base and name access before merging layouts or aliasing the descriptor.

## Offline reproduction

In the project-local ABI scan (`build/abi_2e99a55.json`), filter `findings` by the two qualified names and `MmDkPage`. In VC9 CI (`build/ci_v4_integrity23/report.json`), look up the caller names above in `unresolved` and `relocation_evidence.unresolved`, then compare `targets[].landed_symbol` and `target_support` with v4 (`build/relocs/v4_local_slots_5.json`) `sites` filtered by exact `symbol` or destination `target`. The v4 file SHA-256 matches CI's `relocation_evidence.report_sha256`. Counts cover reported relocations only.
