#pragma once
#include "nfs_structs.h"
#include "MiscGameFuncs.h"
#include "Settings.h"
#include <map>
#include "Injector.h"

namespace UnrestrictedCarTextures {
    // TODO causes linked list corruption ??? or just a coincidence ???

    static std::map<DWORD, LoadedTexturePack*> CarNameHashToTexturePack;
    static std::map<LoadedTexturePack*, LoadedSkin*> LoadedSkinsWaitingOnTextures;

    auto LoadedSkin__GetTextureHashes = (int(__fastcall*)(LoadedSkin * this_, DWORD edx, DWORD * buf, int param2, int usePerm)) 0x0;//0844280;
    auto UnloadTexturePack_bFree = (void(__cdecl*)(void*, LoadedTexturePack*)) 0x0;
    auto LoadedTexturePackCallbackBridge = (void(__cdecl*)(LoadedTexturePack*)) 0x0;
    auto AllocateSkinLayers = (void(__fastcall*) (DWORD ecx, DWORD edx, DWORD * hashes, DWORD numLayers, LoadedSkinLayer * layers, DWORD numLayers2, DWORD unk)) 0x0;

    auto GetCarTypeInfoFromHash = (CarTypeInfo * (__cdecl*)(DWORD param_1)) 0x0; //CarTypeInfo*
    auto GetTempCarSkinTextures = (DWORD(__cdecl*)(int*, int, int, DWORD)) 0x0;
    DWORD CarLoader = 0x0;

    constexpr auto MaxTexturesToLoadPerm = 101;

    int __fastcall LoadedSkin__GetTextureHashes_wrapper(LoadedSkin* ecx, DWORD edx, DWORD* buf, int param2, int usePerm) {
        //printf("RideInfo Type=%08x\n", *(DWORD*)ecx->pRideInfo);
        CarNameHashToTexturePack[*(DWORD*)ecx->pRideInfo] = ecx->pLoadedTexturesPack;
        LoadedSkinsWaitingOnTextures[ecx->pLoadedTexturesPack] = ecx;
        return LoadedSkin__GetTextureHashes(ecx, edx, buf, param2, usePerm);
    }

    void __cdecl UnloadTexturePack_bFree_wrapper(void* SlotPool, LoadedTexturePack* ltpk) {
        for (auto& kvp : CarNameHashToTexturePack) {
            if (kvp.second == ltpk) {
                CarNameHashToTexturePack.erase(kvp.first);
                break;
            }
        }
        UnloadTexturePack_bFree(SlotPool, ltpk);
    }


    namespace RideInfo {
        auto GetPreRasterizedLiveryNameHash = (DWORD(__fastcall*)(DWORD pRideInfo)) 0x0082b130;
        auto GetNumRasterizationLayers = (DWORD(__fastcall*)(DWORD pRideInfo)) 0x0083c6e0;
        DWORD mPartsTable, mCompositeSkinHash;

        DWORD GetSkinNameHash(DWORD pRideInfo) {
            auto livery = ((DBCarPart*)(pRideInfo + mPartsTable))[CARSLOTID_LIVERY];
            if (livery.isValid)
                return RideInfo::GetPreRasterizedLiveryNameHash(pRideInfo);
            if (GetNumRasterizationLayers(pRideInfo) > 0)
                return *(DWORD*)(pRideInfo + mCompositeSkinHash); //mCompositeSkinHash 1.21
            return 0;
        }
    }

    enum MappedLightHashType {
        HeadlightL = 0,
        HeadlightR = 1,
        HeadlightGL = 5,
        HeadlightGR = 6,
        BrakelightL = 2,
        BrakelightR = 3,
        BrakelightC = 4,
        BrakelightGL = 7,
        BrakelightGR = 8,
        BrakelightGC = 9
    };
    enum ReplaceLightType {
        Off = 0,
        On = 1,
        Damage = 2
    };

    void __cdecl GetUsedCarTextureInfo_replacement(UsedCarTextureInfo* info, DWORD pRideInfo, DWORD) {
        memset((void*)info, 0, 0x3e4);
        auto ltpk = CarNameHashToTexturePack[*(DWORD*)pRideInfo];

        //printf("Requesting Used Car Texture Info\n");

        info->NumTexturesToLoadPerm = 0;
        info->NumTexturesToLoadTemp = 0;
        if (ltpk) {
            //printf("Loaded texture pack found at %08X\n", ltpk);
            if (ltpk->LoadState == CarLoadState::CARLOADSTATE_LOADED) {
                //printf("Loaded texture pack state: LOADED\n");

                //TODO
                //CHECK WHEELS -> they seem ok ??????


                auto cti = GetCarTypeInfoFromHash(*(DWORD*)pRideInfo);
                char* xname = cti->CarTypeName;
                char cbuf[128];
                sprintf_s(cbuf, "%s_SKIN1", xname);
                info->MappedSkinHash = getBinHash(cbuf);
                info->MappedSpoilerHash = getBinHash("SPOILER_SKIN1");
                info->MappedRoofScoopHash = getBinHash("ROOF_SKIN");

                auto skinNameHash = RideInfo::GetSkinNameHash(pRideInfo);
                if (skinNameHash == 0) {
                    if (cti->Skinnable == 0) {
                        info->ReplaceSkinHash = info->MappedSkinHash;
                        info->ReplaceSpoilerHash = info->MappedSkinHash;
                        info->ReplaceRoofScoopHash = info->MappedSkinHash;
                    }
                    else {
                        info->ReplaceSpoilerHash = getBinHash("DEFAULT_SKIN");
                        info->ReplaceRoofScoopHash = getBinHash("DEFAULT_SKIN");
                        info->ReplaceSkinHash = getBinHash("DEFAULT_SKIN");
                    }
                }
                else {
                    info->ReplaceSkinHash = RideInfo::GetSkinNameHash(pRideInfo);;
                    info->ReplaceSpoilerHash = RideInfo::GetSkinNameHash(pRideInfo);;
                    info->ReplaceRoofScoopHash = RideInfo::GetSkinNameHash(pRideInfo);;
                }

                if (info->ReplaceSkinHash) {
                    //UsedCarTextureAddToTable(info->TexturesToLoadPerm, 0, 0x65, info->ReplaceSkinHash);
                    info->TexturesToLoadPerm[info->NumTexturesToLoadPerm++] = info->ReplaceSkinHash;
                }
                else if (skinNameHash) {
                    //UsedCarTextureAddToTable(info->TexturesToLoadPerm, 0, 0x65, skinNameHash);
                    info->TexturesToLoadPerm[info->NumTexturesToLoadPerm++] = skinNameHash;
                }
                //then wheels


                info->NumTexturesToLoadTemp = GetTempCarSkinTextures(info->TexturesToLoadTemp, 0, 0x65, pRideInfo);


                //TODO check for TEXTURE_NAME attribute... and fix corresponding cars!
                auto headlight = &((DBCarPart*)(pRideInfo + RideInfo::mPartsTable))[0x40]; //SHOULD BE HEADLIGHT LEFT BUT ITS NOT AND I DONT FUCKING KNOW WHY
                auto brakelight = &((DBCarPart*)(pRideInfo + RideInfo::mPartsTable))[0xd]; //SAME BUT BRAKELIGHT LEFT
                //
                //
                sprintf_s(cbuf, "%s_KIT00_HEADLIGHT", xname);
                DWORD HeadlightBase = getBinHash(cbuf);
                sprintf_s(cbuf, "%s_KIT00_BRAKELIGHT", xname);
                DWORD BrakelightBase = getBinHash(cbuf);
                //
                if (headlight->isValid) {
                    auto tex = DBCarPart::GetTextureNameHash(headlight);
                    if (tex) HeadlightBase = tex;
                }
                if (brakelight->isValid) {
                    auto tex = DBCarPart::GetTextureNameHash(brakelight);
                    if (tex) BrakelightBase = tex;
                }


                //THIS DOESNT FUCKING WORK
                //fucking hell its a vanilla bug

                info->ReplaceHeadlightHash[Off] = getBinHash_concat("_OFF", HeadlightBase);
                info->ReplaceHeadlightHash[On] = getBinHash_concat("_ON", HeadlightBase);
                info->ReplaceHeadlightHash[Damage] = getBinHash_concat("_DAMAGE0", HeadlightBase);
                info->ReplaceHeadlightGlassHash[Off] = getBinHash_concat("_GLASS_OFF", HeadlightBase);
                info->ReplaceHeadlightGlassHash[On] = getBinHash_concat("_GLASS_ON", HeadlightBase);
                info->ReplaceHeadlightGlassHash[Damage] = getBinHash_concat("_GLASS_DAMAGE0", HeadlightBase);
                //
                info->ReplaceBrakelightHash[Off] = getBinHash_concat("_OFF", BrakelightBase);
                info->ReplaceBrakelightHash[On] = getBinHash_concat("_ON", BrakelightBase);
                info->ReplaceBrakelightHash[Damage] = getBinHash_concat("_DAMAGE0", BrakelightBase);
                info->ReplaceBrakelightGlassHash[Off] = getBinHash_concat("_GLASS_OFF", BrakelightBase);
                info->ReplaceBrakelightGlassHash[On] = getBinHash_concat("_GLASS_ON", BrakelightBase);
                info->ReplaceBrakelightGlassHash[Damage] = getBinHash_concat("_GLASS_DAMAGE0", BrakelightBase);
                //
                info->MappedLightHash[HeadlightL] = info->ReplaceHeadlightHash[On];
                info->MappedLightHash[HeadlightR] = info->ReplaceHeadlightHash[On];
                info->MappedLightHash[HeadlightGL] = info->ReplaceHeadlightGlassHash[On];
                info->MappedLightHash[HeadlightGR] = info->ReplaceHeadlightGlassHash[On];
                info->MappedLightHash[BrakelightL] = info->ReplaceBrakelightHash[Off];
                info->MappedLightHash[BrakelightR] = info->ReplaceBrakelightHash[Off];
                info->MappedLightHash[BrakelightC] = info->ReplaceBrakelightHash[Off];
                info->MappedLightHash[BrakelightGL] = info->ReplaceBrakelightGlassHash[Off];
                info->MappedLightHash[BrakelightGR] = info->ReplaceBrakelightGlassHash[Off];
                info->MappedLightHash[BrakelightGC] = info->ReplaceBrakelightGlassHash[Off];
                //
                //
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_OFF", xname);
                //printf("Headlight texture: off %08X/%08X", info->ReplaceHeadlightHash[Off], getBinHash(cbuf));
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_ON", xname);
                //printf(" - on %08X/%08X", info->ReplaceHeadlightHash[On], getBinHash(cbuf));
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_DAMAGE0", xname);
                //printf(" - dmg %08X/%08X\n", info->ReplaceHeadlightHash[Damage], getBinHash(cbuf));
                ////
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_GLASS_OFF", xname);
                //printf("Headlight glass texture: off %08X/%08X", info->ReplaceHeadlightGlassHash[Off], getBinHash(cbuf));
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_GLASS_ON", xname);
                //printf(" - on %08X/%08X", info->ReplaceHeadlightGlassHash[On], getBinHash(cbuf));
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_GLASS_DAMAGE0", xname);
                //printf(" - dmg %08X/%08X\n", info->ReplaceHeadlightGlassHash[Damage], getBinHash(cbuf));









                //SO THIS WORKS
                //AND FUCKING VISUAL STUDIO DOESNT LET ME UNCOMMENT WHAT A PIECE OF SHIT



                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_OFF", xname);
                //info->ReplaceHeadlightHash[Off] = getBinHash(cbuf);
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_ON", xname);
                //info->ReplaceHeadlightHash[On] = getBinHash(cbuf);
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_DAMAGE0", xname);
                //info->ReplaceHeadlightHash[Damage] = getBinHash(cbuf);
                ////
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_GLASS_OFF", xname);
                //info->ReplaceHeadlightGlassHash[Off] = getBinHash(cbuf);
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_GLASS_ON", xname);
                //info->ReplaceHeadlightGlassHash[On] = getBinHash(cbuf);
                //sprintf_s(cbuf, "%s_KIT00_HEADLIGHT_GLASS_DAMAGE0", xname);
                //info->ReplaceHeadlightGlassHash[Damage] = getBinHash(cbuf);
                ////
                ////
                //sprintf_s(cbuf, "%s_KIT00_BRAKELIGHT_OFF", xname);
                //info->ReplaceBrakelightHash[Off] = getBinHash(cbuf);
                //sprintf_s(cbuf, "%s_KIT00_BRAKELIGHT_ON", xname);
                //info->ReplaceBrakelightHash[On] = getBinHash(cbuf);
                //sprintf_s(cbuf, "%s_KIT00_BRAKELIGHT_DAMAGE0", xname);
                //info->ReplaceBrakelightHash[Damage] = getBinHash(cbuf);
                ////
                //sprintf_s(cbuf, "%s_KIT00_BRAKELIGHT_GLASS_OFF", xname);
                //info->ReplaceBrakelightGlassHash[Off] = getBinHash(cbuf);
                //sprintf_s(cbuf, "%s_KIT00_BRAKELIGHT_GLASS_ON", xname);
                //info->ReplaceBrakelightGlassHash[On] = getBinHash(cbuf);
                //sprintf_s(cbuf, "%s_KIT00_BRAKELIGHT_GLASS_DAMAGE0", xname);
                //info->ReplaceBrakelightGlassHash[Damage] = getBinHash(cbuf);
                ////
                //info->MappedLightHash[HeadlightL] = info->ReplaceHeadlightHash[On];
                //info->MappedLightHash[HeadlightR] = info->ReplaceHeadlightHash[On];
                //info->MappedLightHash[HeadlightGL] = info->ReplaceHeadlightGlassHash[On];
                //info->MappedLightHash[HeadlightGR] = info->ReplaceHeadlightGlassHash[On];
                //info->MappedLightHash[BrakelightL] = info->ReplaceBrakelightHash[Off];
                //info->MappedLightHash[BrakelightR] = info->ReplaceBrakelightHash[Off];
                //info->MappedLightHash[BrakelightC] = info->ReplaceBrakelightHash[Off];
                //info->MappedLightHash[BrakelightGL] = info->ReplaceBrakelightGlassHash[Off];
                //info->MappedLightHash[BrakelightGR] = info->ReplaceBrakelightGlassHash[Off];
                //info->MappedLightHash[BrakelightGC] = info->ReplaceBrakelightGlassHash[Off];

                auto StreamingEntries = ltpk->pStreamingPack->pTexturePackHeader->TextureStreamEntryTable;
                for (int i = 0; i < ltpk->pStreamingPack->pTexturePackHeader->pTexturePack->NumTextures; i++) {
                    //printf("Adding node hash %08X\n", StreamingEntries[i].NameHash);
                    info->TexturesToLoadPerm[info->NumTexturesToLoadPerm++] = StreamingEntries[i].NameHash;
                    if (info->NumTexturesToLoadPerm >= MaxTexturesToLoadPerm) break; //basic safety
                }
                LoadedSkinsWaitingOnTextures.erase(ltpk);
            }
        }
    }

    void __cdecl LoadedTexturePackCallbackBridge_wrapper(LoadedTexturePack* ltpk) {
        //printf("CALLBACK\n");
        ltpk->LoadState = CARLOADSTATE_LOADED;
        auto skin = LoadedSkinsWaitingOnTextures[ltpk];
        if (skin) {
            //printf("textures loaded, fixing skin...\n");
            DWORD buf[0x80];
            auto numLayers = LoadedSkin__GetTextureHashes(skin, 0, buf, 0x80, 1);
            //printf("%d textures should be applied on skin\n", numLayers);
            skin->NumLoadedSkinLayersPerm = numLayers;
            AllocateSkinLayers(CarLoader, 0, buf, numLayers, (LoadedSkinLayer*)skin->LoadedSkinLayersPerm, numLayers, 0);
            LoadedSkinsWaitingOnTextures.erase(ltpk);
        }
        LoadedTexturePackCallbackBridge(ltpk);
    }

    void __fastcall AllocateSkinLayers_wrapper(DWORD ecx, DWORD edx, DWORD* hashes, DWORD numLayers, LoadedSkinLayer* layers, DWORD numLayers2, DWORD unk) {
        if (numLayers != 0) AllocateSkinLayers(ecx, edx, hashes, numLayers, layers, numLayers2, unk);
        //else printf("NOT ENOUGH TEXTURES, AllocateSkinLayers skipped\n");
    }

    void Inject() {
        switch (CURRENT_GAME_VERSION) {
        case UC_1_21:
            GetCarTypeInfoFromHash = (CarTypeInfo * (__cdecl*)(DWORD param_1)) 0x00817940;
            GetTempCarSkinTextures = (DWORD(__cdecl*)(int*, int, int, DWORD)) 0x0083d8e0;
            CarLoader = 0x0126fd88;
            RideInfo::GetPreRasterizedLiveryNameHash = (DWORD(__fastcall*)(DWORD pRideInfo)) 0x0082b130;
            RideInfo::GetNumRasterizationLayers = (DWORD(__fastcall*)(DWORD pRideInfo)) 0x0083c6e0;
            RideInfo::mPartsTable = 0x3d0;
            RideInfo::mCompositeSkinHash = 0x3c4;

            LoadedSkin__GetTextureHashes = utils::call(0x00854ec7, LoadedSkin__GetTextureHashes_wrapper);
            UnloadTexturePack_bFree = utils::call(0x0083d4af, UnloadTexturePack_bFree_wrapper);
            utils::call(0x8442B2, GetUsedCarTextureInfo_replacement);
            utils::call(0x858744, GetUsedCarTextureInfo_replacement);
            utils::call(0x84827e, GetUsedCarTextureInfo_replacement);
            utils::call(0x8460bb, GetUsedCarTextureInfo_replacement);

            LoadedTexturePackCallbackBridge = utils::set(0x00854828, LoadedTexturePackCallbackBridge_wrapper);
            AllocateSkinLayers = utils::call(0x00854ede, AllocateSkinLayers_wrapper);
            break;
        case UC_1_0:
            GetCarTypeInfoFromHash = (CarTypeInfo * (__cdecl*)(DWORD param_1)) 0x00843630;
            GetTempCarSkinTextures = (DWORD(__cdecl*)(int*, int, int, DWORD)) 0x0086ca60;
            CarLoader = 0x00d5f690;
            RideInfo::GetPreRasterizedLiveryNameHash = (DWORD(__fastcall*)(DWORD pRideInfo)) 0x00858be0;
            RideInfo::GetNumRasterizationLayers = (DWORD(__fastcall*)(DWORD pRideInfo)) 0x0086b830;
            RideInfo::mPartsTable = 0x5c;
            RideInfo::mCompositeSkinHash = 0x50;

            LoadedSkin__GetTextureHashes = utils::call(0x008840f7, LoadedSkin__GetTextureHashes_wrapper);
            UnloadTexturePack_bFree = utils::call(0x0086c62f, UnloadTexturePack_bFree_wrapper);
            utils::call(0x00873a72, GetUsedCarTextureInfo_replacement);
            utils::call(0x008757ab, GetUsedCarTextureInfo_replacement);
            utils::call(0x0087791e, GetUsedCarTextureInfo_replacement);

            LoadedTexturePackCallbackBridge = utils::set(0x00883a68, LoadedTexturePackCallbackBridge_wrapper);
            AllocateSkinLayers = utils::call(0x0088410e, AllocateSkinLayers_wrapper);
            break;
        }
    }
}