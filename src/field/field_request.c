#include "../../include/types.h"
#include "../../include/pokemon.h"
#include "../../include/map_events_internal.h"
#include "../../include/constants/buttons.h"
#include "../../include/constants/file.h"
#include "../../include/constants/flags.h"
#include "../../include/constants/maps.h"
#include "../../include/constants/species.h"
#include "../../include/bag.h"

/**
 * See https://github.com/BluRosie/hg-engine/commit/4993e6b6c4addec83959f55f560005385563d541
 */

/**
 *  @brief clear overworld request flags
 *
 *  @param req OVERWORLD_REQUEST_FLAGS structure to clear
 */
void ClearOverworldRequestFlags(OVERWORLD_REQUEST_FLAGS *req)
{
    req->TalkCheck    = 0;
    req->StepCheck    = 0;
    req->MenuOpen     = 0;
    req->unk0_0018    = 0;
    req->CnvButton    = 0;
    req->MatCheck     = 0;
    req->PushCheck    = 0;
    req->MoveCheck    = 0;
    req->FloatCheck   = 0;
    req->DebugMenu    = 0;
    req->DebugBattle  = 0;
    req->DebugHook    = 0;
    req->DebugKeyPush = 0;

    // Custom actions
    req->OpenPCCheck  = 0;
    req->OverworldHealCheck = 0;

    req->Site = 0xFF;
    req->PushSite = 0xFF;
}

/**
 *  @brief set new overworld request flags depending on buttons pressed
 *
 *  @param req OVERWORLD_REQUEST_FLAGS structure to set flags in
 *  @param trg buttons that are pressed on this frame
 */
void SetOverworldRequestFlags(OVERWORLD_REQUEST_FLAGS *req, u16 trg)
{
    if ((trg & PAD_BUTTON_R)) {
        req->OpenPCCheck = TRUE;
    }

    if ((trg & PAD_BUTTON_L)) {
        req->OverworldHealCheck = TRUE;
    }
}

/**
 *  @brief handle overworld request flags
 *
 *  @param req OVERWORLD_REQUEST_FLAGS structure to set flags in
 */
void CheckOverworldRequestFlags(OVERWORLD_REQUEST_FLAGS *req, FieldSystem *fsys)
{
    if (req->OpenPCCheck && CheckScriptFlag(FLAG_BOX_LINK)) {
        // Box Link cannot be used while confronting the Elite Four
        if (fsys->location->mapId >= MAP_T10R0201 // Inidgo Plateau - Will's Room
            && fsys->location->mapId <= MAP_T10R0601) { // Inidgo Plateau - Lance's Room
            EventSet_Script(fsys, 2074, NULL);
        } else {
            SetScriptFlag(0x18F);
            EventSet_Script(fsys, 2010, NULL);
        }
    } else if (req->OverworldHealCheck && CheckScriptFlag(FLAG_GOT_STARTER)) {
        EventSet_Script(fsys, 2075, NULL);
    }
}
