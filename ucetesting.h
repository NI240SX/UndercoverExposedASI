#pragma once
#include <sys/types.h>
#include <iostream>
#include "Injector.h"
#include "nfs_structs.h"
#include "MiscGameFuncs.h"
#include "AttribEditor.h"
#include "DayNight.h"
#include "FreeroamMusic.h"
#include "Settings.h"
#include "FEAftermarketMenu.h"
#include <cmath>

#if !LITEVERSION

DWORD TheCarPartDatabase = 0x01864aa0; //for 1.21
namespace CarPartDatabase {
    auto GetNumCarParts = (int (__fastcall*)(DWORD, void* edx, int, int, UINT, int)) 0x00851570;
    auto GetFirstCarPart = (DBCarPart* (__fastcall*)(DWORD, void* edx, const char*, int, int, UINT, int)) 0x0084ec80;
    auto GetNextCarPart = (DBCarPart * (__fastcall*)(DWORD, void* edx, const char*, DBCarPart*, int, int, UINT, int)) 0x0084ecb0;
}
namespace _GameFlow {
    namespace Stage {
        auto Stage = (void (__fastcall*)(DWORD this_, DWORD edx, const char* callback_name, DWORD other_stage)) 0x00690c00;
    }
    namespace LoadCarHeavenStage {
        auto CreateStage = (void(__cdecl*)(bool)) 0x005de2c0;
	}
}
namespace CollisionGeometry {
	auto Lookup = (void* (__cdecl*)(DWORD)) 0x006c98a0; //CollisionGeometry::Collection
    namespace Collection {
		auto GetRoot = (void* (__fastcall*)(void*)) 0x00896dd0;
    }
}
auto RideInfo__GetPart = (DBCarPart*(__fastcall*)(byte*, void* edx, int)) 0x00817990;
auto eastl__vector_unsigned_int_bstl__allocator__DoInsertValue = (void (__fastcall *)(struct eastl::vector<unsigned int, bstl::allocator>*, DWORD edx, UINT*, UINT*)) 0x00796e30;
auto FECarHeaven__SetAttribCamera = (void(__fastcall*)(DWORD FECarHeaven, DWORD edx, const char*)) 0x005cf490;
auto AutoSculpt__ResetRegion = (void(__fastcall*)(void* AutoSculpt, DWORD edx, DWORD RegionID)) 0x0083eff0;

class FEDebugCarTestStateManager** TheDebugCarTestStateManager = (class FEDebugCarTestStateManager**)0x012ab164;
void* DebugCarTestAutosculpt = (void*)0x018654c8;

FEStateManager::vftable* default_statemgr_vt = (FEStateManager::vftable*)0x00b79bdc; //for 1.21 

auto FEStateManager__ProcessTransition = (void(__fastcall*)(FEStateManager*))0x00564eb0;
auto SetShaperLightCarsFE = (void(__fastcall*)(DWORD))0x00739440;

FEStateManager::vftable FEDebugCarTestvftable;

class FEDebugCarTestStateManager : FEStateManager {
    //struct FEStateManager __inherit_0;
public:
    byte mScreenConstructed;
    eastl::vector<unsigned int, bstl::allocator> mPresetCarList;
    eastl::vector<unsigned int, bstl::allocator> mCarList;
    int mCurBodyKitType;
    int mCurBodyKitNumber;
    int mCurSlot;
    DWORD unknown_78;
    DWORD unknown_7c;
    byte mCurRideInfo[0x1ca0]; //ONLY WORKS FOR 1.18 AS 1.0 HAS SHORTER RIDEINFOS
    byte mBackupRideInfo[0x1ca0];
    Attrib::Gen::presetride mCurPresetRide;
    int mCurPresetRideIndex;
    Attrib::Gen::pvehicle mCurCar;
    int mCurCarIndex;
    SafeCarPart mpBackupPart;
    SafeCarPart mpCurPart;
    byte mBackupCarGuysCamera;
    int mBackupForceLODALoadingOnCurrentGen;
    int mNumCurParts;
    int mCurPartKey;
    int mCurPartIndex;
    int mNumCurKits;
    int mCurKitIndex;
    DBCarPart** mVinylList;
    int mNumVinyls;
    DBCarPart** mVinylColorList;
    int mNumVinylColors;

    static void(__fastcall* BackupRideInfo)(FEDebugCarTestStateManager*);
    static void(__fastcall* RefreshPartData)(FEDebugCarTestStateManager*);
    static void(__fastcall* JumpToKit)(FEDebugCarTestStateManager*, DWORD, DBCarPart*);
    static void(__fastcall* JumpToFirstKit)(FEDebugCarTestStateManager*);
    static void(__fastcall* JumpToCarSlot)(FEDebugCarTestStateManager*, DWORD, int);
    static void(__fastcall* SetCurrentCar)(FEDebugCarTestStateManager*, DWORD, UINT);
    static void(__fastcall* JumpToPresetRide)(FEDebugCarTestStateManager*, DWORD, UINT);
    static void(__fastcall* RefreshBodyKitName)(FEDebugCarTestStateManager*);
    static void(__fastcall* JumpToLastKit)(FEDebugCarTestStateManager*);
    static void(__fastcall* ScrollPrevBodyKitNumber)(FEDebugCarTestStateManager*);
    static void(__fastcall* ScrollNextBodyKitNumber)(FEDebugCarTestStateManager*);
    static void(__fastcall* ScrollPrevPart)(FEDebugCarTestStateManager*);
    static void(__fastcall* ScrollNextPart)(FEDebugCarTestStateManager*);
    static void(__fastcall* ScrollNextKit)(FEDebugCarTestStateManager*);
    static void(__fastcall* ScrollPrevKit)(FEDebugCarTestStateManager*);
    static void(__fastcall* ScrollNextPresetRide)(FEDebugCarTestStateManager*);
    static void(__fastcall* ScrollPrevPresetRide)(FEDebugCarTestStateManager*);

    static enum eState {
        STATE_UNINITIALIZED = 0,
        STATE_MAIN = 1
	};

public:
    FEDebugCarTestStateManager() {
        memset(this, 0, 0x3a3c); //debugging
		printf("FEDebugCarTestStateManager at %08X\n", this);

        //from x360 decomp
        this->mCurState = STATE_UNINITIALIZED;
        this->mEntryPoint = 0;
        this->__vt = default_statemgr_vt;
        this->mExitPoint = -1;
        this->mNextState = -1;
        this->mPrevState = -1;
        this->mSubState = 0;
        this->mNextScreen = 0;
        this->mNextStateValid = 0;
        this->mExitingAllStateManagers = 0;
        this->mNumScreensPushed = 0;
        this->mNumScreensToPop = 0;
        this->mParentManager = NULL;
        this->mChildManager = NULL;
        this->mNextManager = NULL;
        this->mStateOptions.HeadNode.next = &this->mStateOptions.HeadNode;
        this->mStateOptions.HeadNode.prev = &this->mStateOptions.HeadNode;
        //UTL::Singleton<>::Singleton<>((Singleton<> *) & this->mScreenConstructed); //manages the single reference value; done outside
        this->mScreenConstructed = 0;
        //this->__vt = FE::FEDebugCarTestStateManager::vftable_82051748; //TODO
		this->__vt = &FEDebugCarTestvftable;
        (this->mPresetCarList).__inherit_0.mpBegin = 0;
        (this->mPresetCarList).__inherit_0.mpEnd = 0;
        (this->mPresetCarList).__inherit_0.mpCapacity = 0;
        (this->mPresetCarList).__inherit_0.mAllocator.__inherit_0.mName = (MOD_const__T_RCHAR*)"EASTL vector";
        (this->mCarList).__inherit_0.mpBegin = 0;
        (this->mCarList).__inherit_0.mpEnd = 0;
        (this->mCarList).__inherit_0.mpCapacity = 0;
        (this->mCarList).__inherit_0.mAllocator.__inherit_0.mName = (MOD_const__T_RCHAR*)"EASTL vector";
        this->mCurBodyKitType = 0;
        this->mCurBodyKitNumber = 0;
        this->mCurSlot = 7;





        //auto RideInfo = (void(__fastcall*)(DWORD this_)) 0x00853cd0;
        //auto RideInfo_ConstructorCopy = (void(__fastcall*)(DWORD this_, DWORD, DWORD copyFrom, bool)) 0x008515b0;
        auto RideInfo = (void(__fastcall*)(byte* this_)) 0x00853cd0;
        auto RideInfo_ConstructorCopy = (void(__fastcall*)(byte* this_, DWORD, DWORD copyFrom, bool)) 0x008515b0;

        //RideInfo((*(DWORD*)0x012ab164 + 0x80));
        //RideInfo((*(DWORD*)0x012ab164 + 0x1d20));

        //RideInfo_ConstructorCopy((*(DWORD*)0x012ab164 + 0x80), 0, (*(DWORD*)(*(DWORD*)FECarHeaven + 0x8) + 0x10), true);
        //RideInfo_ConstructorCopy((*(DWORD*)0x012ab164 + 0x1d20), 0, (*(DWORD*)(*(DWORD*)FECarHeaven + 0x8) + 0x10), true);

        //RideInfo_ConstructorCopy(this->mBackupRideInfo, 0, (*(DWORD*)(*(DWORD*)FECarHeaven + 0x8) + 0x10), true);
        //RideInfo_ConstructorCopy(this->mCurRideInfo, 0, (*(DWORD*)(*(DWORD*)FECarHeaven + 0x8) + 0x10), true);
        RideInfo(this->mBackupRideInfo);
        RideInfo(this->mCurRideInfo);
        Attrib::Gen::presetride::constructor(&this->mCurPresetRide, 0, 0, 0);
        this->mCurPresetRideIndex = -1;
        Attrib::Gen::pvehicle::constructor(&this->mCurCar, 0, 0, 0);
        this->mCurCarIndex = 0;
        (this->mpBackupPart).localPart.materialFlags = 0;
        (this->mpBackupPart).localPart.isValid = 0;
        (this->mpBackupPart).pDebugName = NULL;
        (this->mpCurPart).localPart.materialFlags = 0;
        (this->mpCurPart).localPart.isValid = 0;
        (this->mpCurPart).pDebugName = NULL;
        this->mNumCurParts = 0;
        this->mCurPartKey = 0;
        this->mCurPartIndex = 0;
        this->mNumCurKits = 0;
        this->mCurKitIndex = 0;

        if (this->mSubState != -1) {
            auto FVar1 = this->mCurState;
            this->mCurState = STATE_UNINITIALIZED;
            this->mPrevState = FVar1;
            this->__vt->HandleStateChange(this);
            auto uVar4 = CarPartDatabase::GetNumCarParts(TheCarPartDatabase, 0, 0, 0x72, 0, -1);
            this->mNumVinyls = uVar4;
            auto uVar5 = uVar4 << 2;
            if (0x3fffffff < uVar4) {
                uVar5 = 0xffffffff;
            }
            auto ppDVar6 = (DBCarPart**)MemoryAlloc(uVar5, "CarDebugVinylList", *MemBlock_Global);
            this->mVinylList = ppDVar6;
            auto pDVar7 = CarPartDatabase::GetFirstCarPart(TheCarPartDatabase, 0, "CarDebugVinyls", 0, 0x72, 0, -1);
            int iVar10 = 0;
            for (auto iVar9 = 0; (pDVar7 != NULL && (iVar9 < this->mNumVinyls)); iVar9 = iVar9 + 1) {
                *(DBCarPart**)((int)this->mVinylList + iVar10) = pDVar7;
                pDVar7 = CarPartDatabase::GetNextCarPart(TheCarPartDatabase, 0, "CarDebugVinyls", pDVar7, 0, 0x72, 0, -1);
                iVar10 = iVar10 + 4;
            }
        }





        //            *(DWORD*)(*(DWORD*)0x012ab164 + 0x39d0) = -1;
        //*(DWORD*)(*(DWORD*)0x012ab164 + 0x39d8) = MemoryAlloc(0x30, "FEDebugCarTestStateManager stuff", *MemBlock_Cars); //0x18
        //memset(*(void**)(*(DWORD*)0x012ab164 + 0x39d8), 0, 0x30);




        //DWORD CarsCount = (UINT)(*(UINT*)(*DebugVehicleSelection + 0x20) - *(UINT*)(*(DWORD*)DebugVehicleSelection + 0x1c) >> 2);
        //*(DWORD*)(*(DWORD*)0x012ab164 + 0x5c) = MemoryAlloc(CarsCount, "FEDebugCarTestStateManager cars list", *MemBlock_Cars);
        //*(DWORD*)(*(DWORD*)0x012ab164 + 0x60) = *(DWORD*)(*(DWORD*)0x012ab164 + 0x5c) + CarsCount * 4;

        //for (DWORD i = 0; i < CarsCount; i++) {
        //    auto carname = (*(char***)(*DebugVehicleSelection + 0x1c))[i];
        //    std::cout << carname << endl;
        //    (*(DWORD**)(*(DWORD*)0x012ab164 + 0x5c))[i] = getVltHash(carname);
        //}



        //DWORD CarsCount = 330;
        //*(DWORD*)(*(DWORD*)0x012ab164 + 0x5c) = MemoryAlloc(CarsCount, "FEDebugCarTestStateManager cars list", *MemBlock_Cars);
        //*(DWORD*)(*(DWORD*)0x012ab164 + 0x60) = *(DWORD*)(*(DWORD*)0x012ab164 + 0x5c) + CarsCount * 4 - 4;
        //
        //FECarRecord* userProfileCars = (FECarRecord*)(*(DWORD*)0x0129ea64 + 0x88);
        //
        //for (int i = 0; i < 330; i++) {
        //    DWORD carHash;
        //    if (userProfileCars[i].preset != NULL) carHash = userProfileCars[i].preset;
        //    else carHash = userProfileCars[i].pvehicle;
        //
        //    (*(DWORD**)(*(DWORD*)0x012ab164 + 0x5c))[i] = carHash;
        //}
        //seems all right but crasj



        //(FECarRecord*)(*(DWORD*)0x0129ea64 + 0x88); //userprofile cars, FECarRecord[330]
    }

    static void __fastcall CarHeavenLoadedCallback(FEDebugCarTestStateManager* this_) {
		//printf("FEDebugCarTestStateManager::CarHeavenLoadedCallback\n");
		this_->__vt->Push(this_, 0, DebugCarTest, 1, -1);
    }

    static void __fastcall Start(FEDebugCarTestStateManager* this_) {
		//printf("FEDebugCarTestStateManager::Start\n");
        this_->mScreenConstructed = 0;
        if (*FECarHeaven == NULL) {
            _GameFlow::LoadCarHeavenStage::CreateStage(true);
            auto this_00 = MemoryAlloc(0x30, "", 0);
            //this_00 = (GameFlow::Stage*)FastMem::Alloc_2(&DAT_836cb740, Q);
            if (this_00 != NULL) {
				(*(void (__fastcall *)(DWORD, int, const char*, FEDebugCarTestStateManager*, void (__fastcall*)(FEDebugCarTestStateManager*), int, int, int, int, int, int))0x00542630)
                    (this_00, 0, "FEDebugCarTestStateManager_CarHeavenLoadedCallback", this_, CarHeavenLoadedCallback,0,0,0,0,0,0);


    //            _GameFlow::Stage::Stage(this_00, 0, "FEDebugCarTestStateManager_CarHeavenLoadedCallback", NULL);
    //            *(FEDebugCarTestStateManager**)(this_00 + 0x10) = this_;
    //            *(void**)(this_00 + 0x14) = CarHeavenLoadedCallback;
    //            *(DWORD*)(this_00 + 0x18) = 0;
    //            *(DWORD*)(this_00 + 0x1c) = 0;
    //            *(DWORD*)(this_00 + 0x20) = 0;
    //            *(DWORD*)(this_00 + 0x24) = 0;
    //            *(DWORD*)(this_00 + 0x28) = 0;
    //            *(DWORD*)(this_00 + 0x2c) = 0;
    //            //this_00->__vt = (undefined*) &PTR_ ? ? _G ? $MCallStage@VFEDebugCarTestStateManager@FE@@@GameFlow@@UAAPAXI@Z_820486a0;
    //            *(DWORD*)(this_00) = 0x00b762b8; //vftable for FECarsStateManager, should be fineeeeeeeeeeeeeee tm
				//printf("FEDebugCarTestStateManager::Start - MCallStage at %08X\n", this_00);
    //            DebugBreak();
            }
        }
        else {
			this_->__vt->Push(this_, 0, DebugCarTest, 1, -1);
        }
    }

    static void __fastcall HandlePadAccept(FEDebugCarTestStateManager* this_) {
        DBCarPart* pDVar1;
        byte bVar2;
        short sVar3;
        SafeCarPart* pSVar4;
        SafeCarPart* pSVar5;
        int lVar6;

        pSVar5 = &this_->mpCurPart;
        pSVar4 = &this_->mpBackupPart;
        lVar6 = 5;
        do {
            pDVar1 = &pSVar5->localPart;
            bVar2 = (pSVar5->localPart).CarTypeNameHashIndex;
            sVar3 = (pSVar5->localPart).AttributeTableOffset;
            pSVar5 = (SafeCarPart*)&(pSVar5->localPart).partAttributes;
            (pSVar4->localPart).isValid = pDVar1->isValid;
            (pSVar4->localPart).CarTypeNameHashIndex = bVar2;
            (pSVar4->localPart).AttributeTableOffset = sVar3;
            pSVar4 = (SafeCarPart*)&(pSVar4->localPart).partAttributes;
            lVar6 = lVar6 + -1;
        } while (lVar6 != 0);
    }

    static void __fastcall HandleFlowDone(FEStateManager*, DWORD, DWORD) {
        SetShaperLightCarsFE(FECarShaperRigDefault);
    }

    static void __fastcall HandlePadBack(FEStateManager* this_) {
        this_->mSubState = 4;
        this_->mNextManager = this_->mParentManager;
        FEStateManager__ProcessTransition(this_);
    }

    static void __fastcall HandlePadButton4(FEDebugCarTestStateManager* this_) {
        (this_->mpBackupPart).localPart.isValid = 0;
    }

    static void __fastcall HandlePadButton5(FEDebugCarTestStateManager* this_) {
        if (&this_->mpCurPart == NULL) return;
        (this_->mpCurPart).localPart.materialFlags++; //simplified logic
        if ((this_->mpCurPart).localPart.materialFlags > 8) this_->mpCurPart.localPart.materialFlags = 0; //ePartMaterialFlags::NUM_PART_MAT - 1
        JumpToKit(this_, 0, &(this_->mpCurPart).localPart);
        return;
    }

#define bPrintf printf

    static void __fastcall HandleEnterComplete(FEDebugCarTestStateManager* this_) {
		//printf("FEDebugCarTestStateManager::HandleEnterComplete - mCurState: %d, expected %d\n", this_->mCurState, STATE_MAIN);
        if (this_->mCurState == STATE_MAIN) {
			this_->mScreenConstructed = 1;
            if (*FECarHeaven != NULL) {
				FECarHeaven__SetAttribCamera(*FECarHeaven, 0, "VINYL");
            }
            SetShaperLightCarsFE(FECarShaperRigCustomization);
            //AutoSculpt__Reset(DebugCarTestAutosculpt);
            auto AVar1 = 0;
            do {
                AutoSculpt__ResetRegion(DebugCarTestAutosculpt, 0, AVar1);
                AVar1++;
            } while (AVar1 < 0x28);
            
            //TODO eastl map init... or not?
            (this_->mPresetCarList).__inherit_0.mpEnd = (this_->mPresetCarList).__inherit_0.mpBegin;
            (this_->mCarList).__inherit_0.mpEnd = (this_->mCarList).__inherit_0.mpBegin;

            auto presetrideClass = Attrib::Database::GetClass(*Attrib::DatabasePrivate, 0, getVltHash("presetride"));
            if (presetrideClass) {
                DWORD nextPresetRide = Attrib::Class::GetFirstCollection(presetrideClass);
                //peVar10 = cars_map.__inherit_0.mAnchor.mpNodeLeft;
                while (//cars_map.__inherit_0.mAnchor.mpNodeLeft = peVar10, 
                    nextPresetRide != 0) {
                    Attrib::Collection* pAVar5 = Attrib::FindCollection(getVltHash("presetride"), nextPresetRide, NULL);
					Attrib::Gen::presetride presetride;
                    Attrib::Instance::constructor(&presetride, 0, pAVar5, 0);
                    if (presetride.mLayoutPtr == NULL) presetride.mLayoutPtr = (Attrib::Gen::presetride::_LayoutStruct*)Attrib::DefaultDataArea(0x24);
                    if (presetride.mCollection == NULL) bPrintf("PRESET WARNING : presetRide %x is invalid, how did we get there ?\n", nextPresetRide);
                    else {
                        auto pMVar13 = (presetride.mLayoutPtr)->PresetName;
                        auto carTypeRefSpec = (Attrib::RefSpec*)Attrib::Instance::GetAttributePointer(&presetride, 0, getVltHash("CarType"), 0);
                        if (carTypeRefSpec == NULL) carTypeRefSpec = (Attrib::RefSpec*)Attrib::DefaultDataArea(0xc);
						Attrib::Gen::pvehicle pvehicle;
                        Attrib::Instance::constructor_RefSpec(&pvehicle, 0, carTypeRefSpec, 0);
                        if (pvehicle.mLayoutPtr == NULL) pvehicle.mLayoutPtr = (Attrib::Gen::pvehicle::_LayoutStruct*)Attrib::DefaultDataArea(0x28);
                        if (pvehicle.mCollection == NULL) {
                            bPrintf("Preset ride %s does not reference a valid pvehicle. Ignored.\n",pMVar13);
                        LAB_8288a5a8:
                            Attrib::Instance::destructor(&pvehicle);
                        }
                        else {
                            auto pvehicleName = (pvehicle.mLayoutPtr)->CollectionName;
                            auto pCVar6 = CollisionGeometry::Lookup(((pvehicle.mLayoutPtr)->MODEL).mHash32);
                            if ((pCVar6 == NULL) || (CollisionGeometry::Collection::GetRoot(pCVar6) == NULL)) {
                                bPrintf("Car %s has no valid collision geometry. Preset ride %s ignored. \n", pvehicleName, pMVar13);
                                Attrib::Instance::destructor(&pvehicle);
                            }
                            else {
                                //auto uVar8 = Attrib::Gen::pvehicle::Num_car_tuning(&pvehicle);
                                UINT uVar8;
                                { //inlined the function
                                    Attrib::Attribute* pAVar1;
                                    Attrib::Attribute aAStack_20[16];
                                    pAVar1 = Attrib::Instance::Get(&pvehicle, 0, aAStack_20, getVltHash("car_tuning"));
                                    uVar8 = Attrib::Attribute::GetLength(pAVar1);
                                }
                                if (uVar8 < 1) { //was uVar8 < 3
                                    bPrintf("Car %s does not have all the references to its physics tunings for all modes. Preset ride %s ignored.\n", pvehicleName, pMVar13);
                                    Attrib::Instance::destructor(&pvehicle);
                                }
                                else {
                                    //string.mAllocator.__inherit_0.mName =
                                    //    (bstl::base_allocator)s_EASTL_basic_string_822f81a0;
                                    //string.mpBegin = 0;
                                    //string.mpEnd = 0;
                                    //string.mpCapacity = 0;
                                    //eastl::basic_string<>::RangeInitialize
                                    //((basic_string<> *) & string, (char*)pMVar13);
                                    //pVVar9 = eastl::map<>::operator[]
                                    //(amStack_a0, (basic_string<>*)& string);
                                    //*pVVar9 = nextPresetRide;
                                    //if ((string.mpCapacity - string.mpBegin < 2) ||
                                    //    (string.mpBegin == 0)) goto LAB_8288a5a8;
                                    //FastMem::Free((FastMem*)&DAT_836cb740, (void*)string.mpBegin,
                                    //    string.mpCapacity - string.mpBegin,
                                    //    (char*)string.mAllocator.__inherit_0.mName);

                                    //auto entryName = new string((char*)pMVar13);

                                    auto presetHash = getVltHash((const char*)presetride.mLayoutPtr->PresetName);

									//printf("Preset ride %s added to list with hash %x\n", presetride.mLayoutPtr->PresetName, presetHash);
                                    auto puVar2 = (UINT*)(this_->mPresetCarList).__inherit_0.mpEnd;
                                    if (puVar2 < (UINT*)(this_->mPresetCarList).__inherit_0.mpCapacity) {
                                        (this_->mPresetCarList).__inherit_0.mpEnd = (int)(puVar2 + 1);
                                        if (puVar2 != NULL) {
                                            *puVar2 = presetHash;
                                        }
                                    }
                                    else {
                                        eastl__vector_unsigned_int_bstl__allocator__DoInsertValue(&this_->mPresetCarList, 0, puVar2, &presetHash);
                                    }


                                    Attrib::Instance::destructor(&pvehicle);
                                }
                            }
                        }
                    }
                    nextPresetRide = Attrib::Class::GetNextCollection(presetrideClass, 0, nextPresetRide);
                    Attrib::Instance::destructor(&presetride);
                    //peVar10 = cars_map.__inherit_0.mAnchor.mpNodeLeft;
                }

                //list making logic added in the loop instead
                //if (peVar10 != (eastl::rbtree_node_base*)&cars_map) {
                //    do {
                //        puVar2 = (uint*)(this->mPresetCarList).__inherit_0.mpEnd;
                //        if (puVar2 < (uint*)(this->mPresetCarList).__inherit_0.mpCapacity) {
                //            (this->mPresetCarList).__inherit_0.mpEnd = (int)(puVar2 + 1);
                //            if (puVar2 != NULL) {
                //                *puVar2 = (uint)peVar10[2].mpNodeRight;
                //            }
                //        }
                //        else {
                //            eastl::vector<>::DoInsertValue
                //            ((vector<> *) & this->mPresetCarList, puVar2, (uint*)(peVar10 + 2));
                //        }
                //        peVar10 = (eastl::rbtree_node_base*)
                //            eastl::RBTreeIncrement((rbtree_node_base*)peVar10);
                //    } while (peVar10 != (eastl::rbtree_node_base*)&cars_map);
                //}
                //eastl::rbtree<>::DoNukeSubtree
                //((rbtree<> *)amStack_a0,
                //    (rbtree_node<> *)cars_map.__inherit_0.mAnchor.mpNodeParent);
                //cars_map.__inherit_0.mAnchor.mpNodeRight = (eastl::rbtree_node_base*)&cars_map;
                //cars_map.__inherit_0.mAnchor.mpNodeLeft = (eastl::rbtree_node_base*)&cars_map;
                //cars_map.__inherit_0.mAnchor.mpNodeParent = NULL;
                //cars_map.__inherit_0.mAnchor._12_4_ = cars_map.__inherit_0.mAnchor._12_4_ & 0xffffff;
                //cars_map.__inherit_0.mnSize = 0;

                auto pvehicleClass = Attrib::Database::GetClass(*Attrib::DatabasePrivate, 0, getVltHash("pvehicle"));
                
                auto nextPVehicle = Attrib::Class::GetFirstCollection(pvehicleClass);
                //peVar10 = cars_map.__inherit_0.mAnchor.mpNodeLeft;
                while (//cars_map.__inherit_0.mAnchor.mpNodeLeft = peVar10,
                    nextPVehicle != NULL) {
                    auto pAVar5 = Attrib::FindCollection(getVltHash("pvehicle"), nextPVehicle, NULL);
                    Attrib::Gen::pvehicle pvehicle_;
                    Attrib::Instance::constructor(&pvehicle_, 0, pAVar5, 0);
                    if (pvehicle_.mLayoutPtr == NULL) pvehicle_.mLayoutPtr = (Attrib::Gen::pvehicle::_LayoutStruct*)Attrib::DefaultDataArea(0x28);
                    if (pvehicle_.mCollection == NULL) {
						bPrintf("PRESET WARNING : pvehicle %x is invalid, how did we get there ?\n", nextPVehicle);
                    }
                    else {
                        auto pCVar6 = CollisionGeometry::Lookup(((pvehicle_.mLayoutPtr)->MODEL).mHash32);
                        if ((pCVar6 == NULL) ||
                            (CollisionGeometry::Collection::GetRoot(pCVar6) == NULL)) {
                            bPrintf("Car %s has no valid collision geometry\n", (pvehicle_.mLayoutPtr)->CollectionName);
                            goto skipPVehicle;
                        }
						Attrib::Attribute aAStack_b0;
                        auto pAVar11 = Attrib::Instance::Get(&pvehicle_, 0, &aAStack_b0, getVltHash("car_tuning"));
                        auto uVar8 = Attrib::Attribute::GetLength(pAVar11);
                        //Attrib::Attribute::destructor(aAStack_b0); //not needed
						if (uVar8 < 1) { //was uVar8 < 3
                            bPrintf("Car %s does not have all the references to its physics tunings for all mode s. Ignored.\n", (pvehicle_.mLayoutPtr)->CollectionName);
                            goto skipPVehicle;
                        }
                        //string.mAllocator.__inherit_0.mName =
                        //    (bstl::base_allocator)s_EASTL_basic_string_822f81a0;
                        //string.mpBegin = 0;
                        //string.mpEnd = 0;
                        //string.mpCapacity = 0;
                        //eastl::basic_string<>::RangeInitialize
                        //((basic_string<> *) & string, (char*)pMVar13);
                        //pVVar9 = eastl::map<>::operator[](amStack_a0, (basic_string<>*)& string);
                        //*pVVar9 = nextPVehicle;
                        //if ((1 < string.mpCapacity - string.mpBegin) && (string.mpBegin != 0)) {
                        //    FastMem::Free((FastMem*)&DAT_836cb740, (void*)string.mpBegin,
                        //        string.mpCapacity - string.mpBegin,
                        //        (char*)string.mAllocator.__inherit_0.mName);
                        //}

                        auto pvehicleHash = getVltHash((const char*)pvehicle_.mLayoutPtr->CollectionName);
						//printf("Car %s added to list with hash %x\n", pvehicle_.mLayoutPtr->CollectionName, pvehicleHash);
                        auto puVar2 = (UINT*)(this_->mCarList).__inherit_0.mpEnd;
                        if (puVar2 < (UINT*)(this_->mCarList).__inherit_0.mpCapacity) {
                            (this_->mCarList).__inherit_0.mpEnd = (int)(puVar2 + 1);
                            if (puVar2 != NULL) {
                                *puVar2 = pvehicleHash;
                            }
                        }
                        else {
                            eastl__vector_unsigned_int_bstl__allocator__DoInsertValue(&this_->mCarList, 0, puVar2, &pvehicleHash);
                        }

                    }
                skipPVehicle:
                    nextPVehicle = Attrib::Class::GetNextCollection(pvehicleClass, 0, nextPVehicle);
                    Attrib::Instance::destructor(&pvehicle_);
                    //peVar10 = cars_map.__inherit_0.mAnchor.mpNodeLeft;
                }
                //(this->mCarList).__inherit_0.mpEnd = (this->mCarList).__inherit_0.mpBegin;
                //if (peVar10 != (eastl::rbtree_node_base*)&cars_map) {
                //    do {
                //        puVar2 = (uint*)(this->mCarList).__inherit_0.mpEnd;
                //        if (puVar2 < (uint*)(this->mCarList).__inherit_0.mpCapacity) {
                //            (this->mCarList).__inherit_0.mpEnd = (int)(puVar2 + 1);
                //            if (puVar2 != NULL) {
                //                *puVar2 = (uint)peVar10[2].mpNodeRight;
                //            }
                //        }
                //        else {
                //            eastl::vector<>::DoInsertValue
                //            ((vector<> *) & this->mCarList, puVar2, (uint*)(peVar10 + 2));
                //        }
                //        peVar10 = (eastl::rbtree_node_base*)
                //            eastl::RBTreeIncrement((rbtree_node_base*)peVar10);
                //    } while (peVar10 != (eastl::rbtree_node_base*)&cars_map);
                //}
                //eastl::rbtree<>::DoNukeSubtree
                //((rbtree<> *)amStack_a0,
                //    (rbtree_node<> *)cars_map.__inherit_0.mAnchor.mpNodeParent);
                //cars_map.__inherit_0.mAnchor.mpNodeRight = (eastl::rbtree_node_base*)&cars_map;
                //cars_map.__inherit_0.mAnchor.mpNodeLeft = (eastl::rbtree_node_base*)&cars_map;
                //cars_map.__inherit_0.mAnchor.mpNodeParent = NULL;
                //cars_map.__inherit_0.mAnchor._12_4_ = cars_map.__inherit_0.mAnchor._12_4_ & 0xffffff;
                //cars_map.__inherit_0.mnSize = 0;
                SetCurrentCar(this_, 0, this_->mCurCarIndex);
                RefreshBodyKitName(this_);
                if (this_->mSubState == -1) {
                    bPrintf("\"ERROR: Using an invalid FEStateManager!\"");
                }
                auto FVar3 = this_->mCurState;
                this_->mCurState = STATE_MAIN;
                this_->mPrevState = FVar3;
                (*(this_->__vt)->HandleStateChange)(this_);
            }
            //eastl::rbtree<>::((rbtree<> *)amStack_a0, (rbtree_node<> *)cars_map.__inherit_0.mAnchor.mpNodeParent);

		}
	}

    static bool __fastcall HasRideInfoChanged(FEDebugCarTestStateManager* this_) {
        DWORD CVar3 = CARSLOTID_BADGING_BUMPER_SET_FRONT;
        do {
            auto iVar1 = RideInfo__GetPart(this_->mCurRideInfo, 0, CVar3);
            auto iVar2 = RideInfo__GetPart(this_->mBackupRideInfo, 0, CVar3);
            if (iVar2 != iVar1) {
                return true;
            }
            CVar3++;
        } while ((int)CVar3 < 0x73);
        return false;
    }

    static void __fastcall JumpToFirstPart(FEDebugCarTestStateManager* this_) {
        this_->mCurPartIndex = 0;
        JumpToFirstKit(this_);
    }
    static void __fastcall JumpToLastPart(FEDebugCarTestStateManager* this_) {
		this_->mCurPartIndex = this_->mNumCurParts - 1;
        JumpToFirstKit(this_);
    }

    static void __fastcall SaveCustomizationData(FEDebugCarTestStateManager* param_1) {
        if (HasRideInfoChanged(param_1)) BackupRideInfo(param_1);
    }

    //static void __fastcall ScrollNextBodyKitType(FEDebugCarTestStateManager* this_) {
    //    int iVar1;
    //    iVar1 = this_->mCurBodyKitType + 1;
    //    if (1 < this_->mCurBodyKitType) {
    //        iVar1 = 0;
    //    }
    //    this_->mCurBodyKitType = iVar1;
    //    RefreshBodyKitName(this_);
    //}
    //static void __fastcall ScrollPrevBodyKitType(FEDebugCarTestStateManager* this_) {
    //    int iVar1;
    //    iVar1 = this_->mCurBodyKitType - 1;
    //    if (this_->mCurBodyKitType < 1) {
    //        iVar1 = 2;
    //    }
    //    this_->mCurBodyKitType = iVar1;
    //    RefreshBodyKitName(this_);
    //}

    //static void __fastcall ScrollNextCar(FEDebugCarTestStateManager* this_) {
    //    int iVar1;
    //    if (this_->mCurPresetRideIndex != -1) return;
    //    iVar1 = this_->mCurCarIndex + 1;
    //    this_->mCurCarIndex = iVar1;
    //    if ((this_->mCarList).__inherit_0.mpEnd - (this_->mCarList).__inherit_0.mpBegin >> 2 <= iVar1) {
    //        this_->mCurCarIndex = 0;
    //    }
    //    SetCurrentCar(this_, 0, this_->mCurCarIndex);
    //}
    //static void __fastcall ScrollPrevCar(FEDebugCarTestStateManager* this_) {
    //    int iVar1;
    //    if (this_->mCurPresetRideIndex != -1) return;
    //    iVar1 = this_->mCurCarIndex - 1;
    //    this_->mCurCarIndex = iVar1;
    //    if (iVar1 < 0) {
    //        this_->mCurCarIndex = ((this_->mCarList).__inherit_0.mpEnd - (this_->mCarList).__inherit_0.mpBegin >> 2) + -1;
    //    }
    //    SetCurrentCar(this_, 0, this_->mCurCarIndex);
    //}

    //static void __fastcall ScrollNextCarSlot(FEDebugCarTestStateManager* this_) {
    //    int iVar1;
    //    RideInfo::SetPart(&this_->mCurRideInfo, 0, this_->mCurSlot, &this_->mpBackupPart, 1);
    //    iVar1 = bSignedMod(this_->mCurSlot + 1, 0x73);
    //    JumpToCarSlot(this_, 0, iVar1);
    //}
    //static void __fastcall ScrollPrevCarSlot(FEDebugCarTestStateManager* this_) {
    //    int iVar1;
    //    RideInfo::SetPart(&this_->mCurRideInfo, 0, this_->mCurSlot, &this_->mpBackupPart, 1);
    //    iVar1 = bSignedMod(this_->mCurSlot - 1, 0x73);
    //    JumpToCarSlot(this_, 0, iVar1);
    //}

    static void Init() {
        FEDebugCarTestvftable.destructor = default_statemgr_vt->destructor; //TODO
        FEDebugCarTestvftable.OnMovieComplete = default_statemgr_vt->OnMovieComplete;
        FEDebugCarTestvftable.OnNotifySound = default_statemgr_vt->OnNotifySound;
        FEDebugCarTestvftable.OnOnlineDisconnect = default_statemgr_vt->OnOnlineDisconnect;
        FEDebugCarTestvftable.OnOnlineGameDisconnect = default_statemgr_vt->OnOnlineGameDisconnect;
        FEDebugCarTestvftable.OnPadButton = default_statemgr_vt->OnPadButton;
        FEDebugCarTestvftable.OnPadButtonRelease = default_statemgr_vt->OnPadButtonRelease;
        FEDebugCarTestvftable.OnScreenTick = default_statemgr_vt->OnScreenTick;
        FEDebugCarTestvftable.OnMouseMoveLeft = default_statemgr_vt->OnMouseMoveLeft;
        FEDebugCarTestvftable.OnMouseMoveRight = default_statemgr_vt->OnMouseMoveRight;
        FEDebugCarTestvftable.SetCanSkipMovie = default_statemgr_vt->SetCanSkipMovie;
        FEDebugCarTestvftable.GetCanSkipMovie = default_statemgr_vt->GetCanSkipMovie;
        FEDebugCarTestvftable.Push = default_statemgr_vt->Push;
        FEDebugCarTestvftable.Start = reinterpret_cast<decltype(FEDebugCarTestvftable.Start)>(Start); //TODO + purecall
        FEDebugCarTestvftable.SetInitialOption = default_statemgr_vt->SetInitialOption;
        FEDebugCarTestvftable.HandleAutosave = default_statemgr_vt->HandleAutosave;
        FEDebugCarTestvftable.HandleScreenLeave = default_statemgr_vt->HandleScreenLeave;
        FEDebugCarTestvftable.HandleButtonPressed = default_statemgr_vt->HandleButtonPressed;
        FEDebugCarTestvftable.HandleButtonHighlight = default_statemgr_vt->HandleButtonHighlight;
        FEDebugCarTestvftable.HandleChildFlowStart = default_statemgr_vt->HandleChildFlowStart;
        FEDebugCarTestvftable.HandleChildFlowDone = default_statemgr_vt->HandleChildFlowDone;
        FEDebugCarTestvftable.HandleEasterEggActivated = default_statemgr_vt->HandleEasterEggActivated;
        FEDebugCarTestvftable.HandleEnterComplete = reinterpret_cast<decltype(FEDebugCarTestvftable.HandleEnterComplete)>(HandleEnterComplete); //TODO
        FEDebugCarTestvftable.HandleEvent = default_statemgr_vt->HandleEvent;
        FEDebugCarTestvftable.HandleExitAll = default_statemgr_vt->HandleExitAll;
        FEDebugCarTestvftable.HandleClearStack = default_statemgr_vt->HandleClearStack;
        FEDebugCarTestvftable.HandleExitComplete = default_statemgr_vt->HandleExitComplete;
		FEDebugCarTestvftable.HandleFlowDone = reinterpret_cast<decltype(FEDebugCarTestvftable.HandleFlowDone)>(HandleFlowDone); //TODO -> SetShaperLightCarsFE(FECarShaperRigDefault);
		FEDebugCarTestvftable.HandleIsGameMode = default_statemgr_vt->HandleIsGameMode; //return 0 and its by the end on the xbox decomp, check position
        FEDebugCarTestvftable.HandleMouseChanged = default_statemgr_vt->HandleMouseChanged;
        FEDebugCarTestvftable.HandleMouseWheelDown = default_statemgr_vt->HandleMouseWheelDown;
        FEDebugCarTestvftable.HandleMouseWheelUp = default_statemgr_vt->HandleMouseWheelUp;
        FEDebugCarTestvftable.HandleMovieComplete = default_statemgr_vt->HandleMovieComplete;
        FEDebugCarTestvftable.HandleMovieStarted = default_statemgr_vt->HandleMovieStarted;
        FEDebugCarTestvftable.HandleNotifySound = default_statemgr_vt->HandleNotifySound; //returns param_3
        FEDebugCarTestvftable.HandleOnlineDisconnect = default_statemgr_vt->HandleOnlineDisconnect;
        FEDebugCarTestvftable.HandleOnlineGameDisconnect = default_statemgr_vt->HandleOnlineGameDisconnect;
		FEDebugCarTestvftable.HandleOptionHighlighted = default_statemgr_vt->HandleOptionHighlighted;
		FEDebugCarTestvftable.HandleOptionSelected = default_statemgr_vt->HandleOptionSelected;
		FEDebugCarTestvftable.HandlePadAccept = reinterpret_cast<decltype(FEDebugCarTestvftable.HandlePadAccept)>(HandlePadAccept); //TODO
		FEDebugCarTestvftable.HandlePadBack = reinterpret_cast<decltype(FEDebugCarTestvftable.HandlePadBack)>(HandlePadBack); //TODO
        FEDebugCarTestvftable.HandlePadDown = default_statemgr_vt->HandlePadDown;
        FEDebugCarTestvftable.HandlePadButton0 = default_statemgr_vt->HandlePadButton0;
        FEDebugCarTestvftable.HandlePadButton1 = default_statemgr_vt->HandlePadButton1;
        FEDebugCarTestvftable.HandlePadButton2 = default_statemgr_vt->HandlePadButton2;
        FEDebugCarTestvftable.HandlePadButton3 = default_statemgr_vt->HandlePadButton3;
		FEDebugCarTestvftable.HandlePadButton4 = reinterpret_cast<decltype(FEDebugCarTestvftable.HandlePadButton4)>(HandlePadButton4); //TODO
		FEDebugCarTestvftable.HandlePadButton5 = reinterpret_cast<decltype(FEDebugCarTestvftable.HandlePadButton5)>(HandlePadButton5); //TODO
        FEDebugCarTestvftable.HandlePadButton6 = default_statemgr_vt->HandlePadButton6;
        FEDebugCarTestvftable.HandlePadButton7 = default_statemgr_vt->HandlePadButton7;
        FEDebugCarTestvftable.HandlePadButton8 = default_statemgr_vt->HandlePadButton8;
        FEDebugCarTestvftable.HandlePadButton9 = default_statemgr_vt->HandlePadButton9;
        FEDebugCarTestvftable.HandlePadButton0Release = default_statemgr_vt->HandlePadButton0Release;
        FEDebugCarTestvftable.HandlePadButton1Release = default_statemgr_vt->HandlePadButton1Release;
        FEDebugCarTestvftable.HandlePadButton2Release = default_statemgr_vt->HandlePadButton2Release;
        FEDebugCarTestvftable.HandlePadButton3Release = default_statemgr_vt->HandlePadButton3Release;
        FEDebugCarTestvftable.HandlePadButton4Release = default_statemgr_vt->HandlePadButton4Release;
        FEDebugCarTestvftable.HandlePadButton5Release = default_statemgr_vt->HandlePadButton5Release;
        FEDebugCarTestvftable.HandlePadButton6Release = default_statemgr_vt->HandlePadButton6Release;
        FEDebugCarTestvftable.HandlePadButton7Release = default_statemgr_vt->HandlePadButton7Release;
        FEDebugCarTestvftable.HandlePadButton8Release = default_statemgr_vt->HandlePadButton8Release;
        FEDebugCarTestvftable.HandlePadButton9Release = default_statemgr_vt->HandlePadButton9Release;
        FEDebugCarTestvftable.HandleLTrigger = default_statemgr_vt->HandleLTrigger;
        FEDebugCarTestvftable.HandleLTriggerRelease = default_statemgr_vt->HandleLTriggerRelease;
        FEDebugCarTestvftable.HandlePadLeft = default_statemgr_vt->HandlePadLeft;
        FEDebugCarTestvftable.HandlePadUp = default_statemgr_vt->HandlePadUp;
        FEDebugCarTestvftable.HandlePadRight = default_statemgr_vt->HandlePadRight;
        FEDebugCarTestvftable.HandleTreePadRight = default_statemgr_vt->HandleTreePadRight;
        FEDebugCarTestvftable.HandlePadStart = default_statemgr_vt->HandlePadStart;
        FEDebugCarTestvftable.HandlePadQuit = default_statemgr_vt->HandlePadQuit;
        FEDebugCarTestvftable.HandleRefresh = default_statemgr_vt->HandleRefresh;
		FEDebugCarTestvftable.HandleRTrigger = default_statemgr_vt->HandleRTrigger;
        FEDebugCarTestvftable.HandleRTriggerRelease = default_statemgr_vt->HandleRTriggerRelease;
		FEDebugCarTestvftable.HandleScreenConstructed = default_statemgr_vt->HandleScreenConstructed;
        FEDebugCarTestvftable.HandleScreenDestructed = default_statemgr_vt->HandleScreenDestructed;
        FEDebugCarTestvftable.HandleScreenDestructing = default_statemgr_vt->HandleScreenDestructing;
        FEDebugCarTestvftable.HandleScreenTick = default_statemgr_vt->HandleScreenTick;
        FEDebugCarTestvftable.HandleGameTick = default_statemgr_vt->HandleGameTick;
        FEDebugCarTestvftable.HandleMouseMoveLeft = default_statemgr_vt->HandleMouseMoveLeft;
        FEDebugCarTestvftable.HandleMouseMoveRight = default_statemgr_vt->HandleMouseMoveRight;
        FEDebugCarTestvftable.HandleScreenTimeout = default_statemgr_vt->HandleScreenTimeout;
        FEDebugCarTestvftable.HandleShowDialog = default_statemgr_vt->HandleShowDialog;
        FEDebugCarTestvftable.HandleSignInComplete = default_statemgr_vt->HandleSignInComplete;
        FEDebugCarTestvftable.HandleStateChange = default_statemgr_vt->HandleStateChange;
        FEDebugCarTestvftable.HandleWidgetValueChanged = default_statemgr_vt->HandleWidgetValueChanged;

        BackupRideInfo = (void(__fastcall*)(FEDebugCarTestStateManager*))0x0053c440;
        RefreshPartData = (void(__fastcall*)(FEDebugCarTestStateManager*))0x00559d90;
        JumpToKit = (void(__fastcall*)(FEDebugCarTestStateManager*, DWORD, DBCarPart*))0x0055a140;
        JumpToFirstKit = (void(__fastcall*)(FEDebugCarTestStateManager*))0x00566c60;
        JumpToCarSlot = (void(__fastcall*)(FEDebugCarTestStateManager*, DWORD, int))0x005791a0;
        SetCurrentCar = (void(__fastcall*)(FEDebugCarTestStateManager*, DWORD, UINT))0x00585bb0;
        JumpToPresetRide = (void(__fastcall*)(FEDebugCarTestStateManager*, DWORD, UINT))0x00585dc0;
        RefreshBodyKitName = (void(__fastcall*)(FEDebugCarTestStateManager*))0x00559fa0;
        JumpToLastKit = (void(__fastcall*)(FEDebugCarTestStateManager*))0x00566cd0;
        ScrollPrevBodyKitNumber = (void(__fastcall*)(FEDebugCarTestStateManager*))0x00566b90;
        ScrollNextBodyKitNumber = (void(__fastcall*)(FEDebugCarTestStateManager*))0x00566c00;
        ScrollPrevPart = (void(__fastcall*)(FEDebugCarTestStateManager*))0x0056fcc0;
        ScrollNextPart = (void(__fastcall*)(FEDebugCarTestStateManager*))0x0056fb70;
        ScrollNextKit = (void(__fastcall*)(FEDebugCarTestStateManager*))0x0056fdf0;
        ScrollPrevKit = (void(__fastcall*)(FEDebugCarTestStateManager*))0x0056fe80;
        ScrollNextPresetRide = (void(__fastcall*)(FEDebugCarTestStateManager*))0x00591d00;
        ScrollPrevPresetRide = (void(__fastcall*)(FEDebugCarTestStateManager*))0x00591db0;

        *TheDebugCarTestStateManager = (FEDebugCarTestStateManager*)MemoryAlloc(0x3a3c, "FEDebugCarTestStateManager", *MemBlock_Global);
        *TheDebugCarTestStateManager = new (*TheDebugCarTestStateManager) FEDebugCarTestStateManager();
    }
};

namespace ucetesting {
    using namespace std;

    //ok mostly
    namespace prints {
        void restoreDisabledPrint0(int v1, int v2, char* text, DWORD* arg1, DWORD* arg2, DWORD* arg3, DWORD* arg4, DWORD* arg5, DWORD* arg6) {
            if (v1 == 7) return; //removes MassiveAdClient bloat
            printf(text, arg1, arg2, arg3, arg4, arg5, arg6);
            printf("\n");
        }

        void* restoreDisabledPrintFixupReturn;
        __declspec(naked) void restoreDisabledPrintFixup() {
            __asm {
                push ebp
                mov ebp, esp
                push esi
                mov esi, dword ptr[ebp + 0x4]
                mov ecx, esi
                jmp restoreDisabledPrintFixupReturn;
            }
        }



        void __cdecl replacePrint_006d9570(DWORD param, char* text, DWORD* arg1, DWORD* arg2, DWORD* arg3, DWORD* arg4, DWORD* arg5, DWORD* arg6) {
            //cout << param << " - " << text << " - " << args << "\n";
            printf(text, arg1, arg2, arg3, arg4, arg5, arg6);
            printf("\n");
        }

        void __cdecl aptDebugPrint(char* str1, char* str2, int int3) {
            std::cout << "[AptDebug] " << str1 << " | " << str2 << " | " << int3 << "\n";
        }

        void __cdecl printfSimpleCdecl(char* text, DWORD* arg1, DWORD* arg2, DWORD* arg3, DWORD* arg4, DWORD* arg5, DWORD* arg6) {
            //cout << text << "\n";
            printf(text, arg1, arg2, arg3, arg4, arg5, arg6);
        }

        void __cdecl Fesl_Debug_replacement(DWORD, DWORD, char* print, DWORD vals) {
            vprintf(print, (va_list)&vals);
            std::cout << "\n";
        }


        void __cdecl somethingPrintName(char, DWORD, char* name) {
            std::cout << name << "\n";
        }


        void(__fastcall* CarSkinManager__NextTask)(DWORD ecx);
        void __fastcall CarSkinManager__NextTask_wrapper(DWORD ecx) {
            using namespace CarSkinManager;
            CarSkinManager__NextTask(ecx);
            const char* pcVar1;
            switch (*(eCarSkinTask*)(ecx + 0x34)) { //mCurrentTask
            case eCST_Finished:
                pcVar1 = "Finished\n";
                break;
            case eCST_Started:
                pcVar1 = "Started\n";
                break;
            case eCST_CanvasBasePaintFill:
                pcVar1 = "CanvasBasePaintFill\n";
                break;
            case eCST_LowerLayersBasePaintFill:
                pcVar1 = "LowerLayersBasePaintFill\n";
                break;
            case eCST_LowerLayersInitialize:
                pcVar1 = "LowerLayersInitialize\n";
                break;
            case eCST_CanvasInitialize:
                pcVar1 = "CanvasInitialize\n";
                break;
            case eCST_CanvasInitializeCompressed:
                pcVar1 = "CanvasInitializeCompressed\n";
                break;
            case eCST_CompressLowerLayers:
                pcVar1 = "CompressLowerLayers\n";
                break;
            case eCST_StepRasterizer:
                pcVar1 = "StepRasterizer\n";
                break;
            case eCST_Finalize:
                pcVar1 = "Finalize\n";
                break;
            case eCST_CopyLowerLayersToCanvas:
                pcVar1 = "CopyLowerLayersToCanvas\n";
                break;
            case eCST_CopyLowerLayersToCanvasCompressed:
                pcVar1 = "CopyLowerLayersToCanvasCompressed\n";
                break;
            case eCST_CopyToDestination:
                pcVar1 = "CopyToDestination\n";
                break;
            case eCST_CopyToDestinationNoCompression:
                pcVar1 = "CopyToDestinationNoCompression\n";
                break;
            default:
                return;
            }
            printf("RENDERING - CarSkinTask: %s", pcVar1);
        }
    }

    //TODO broken quotes
    /*namespace quotes {


        uint32_t* quotes;
        void RandomizeQuotes() {
            //    std::cout << "Quotes table pointer: " << quotes << "\n";


            std::uniform_int_distribution<> quoteTableIndex(1, 6);
            switch (quoteTableIndex(gen)) {
            case 1:
                //keep vanilla
                quotes[0] = getBinHash((char*)"LOADSCREEN_QUOTES_SET1_A");
                quotes[1] = getBinHash((char*)"LOADSCREEN_QUOTES_SET1_A_1");
                quotes[2] = getBinHash((char*)"LOADSCREEN_QUOTES_SET1_B");
                quotes[3] = getBinHash((char*)"LOADSCREEN_QUOTES_SET1_C");
                quotes[4] = getBinHash((char*)"LOADSCREEN_QUOTES_SET1_D");
                quotes[5] = getBinHash((char*)"LOADSCREEN_QUOTES_SET1_E");
                break;
            case 2:
                quotes[0] = getBinHash((char*)"LOADSCREEN_QUOTES_SET2_A");
                quotes[1] = getBinHash((char*)"LOADSCREEN_QUOTES_SET2_B");
                quotes[2] = getBinHash((char*)"LOADSCREEN_QUOTES_SET2_C");
                quotes[3] = getBinHash((char*)"LOADSCREEN_QUOTES_SET2_D");
                quotes[4] = getBinHash((char*)"LOADSCREEN_QUOTES_SET2_D_1");
                quotes[5] = getBinHash((char*)"LOADSCREEN_QUOTES_SET2_E");
                break;
            case 3:
                quotes[0] = getBinHash((char*)"LOADSCREEN_QUOTES_SET3_A");
                quotes[1] = getBinHash((char*)"LOADSCREEN_QUOTES_SET3_B");
                quotes[2] = getBinHash((char*)"LOADSCREEN_QUOTES_SET3_B_1");
                quotes[3] = getBinHash((char*)"LOADSCREEN_QUOTES_SET3_C");
                quotes[4] = getBinHash((char*)"LOADSCREEN_QUOTES_SET3_D");
                quotes[5] = getBinHash((char*)"LOADSCREEN_QUOTES_SET3_D_1");
                break;
            case 4:
                quotes[0] = getBinHash((char*)"LOADSCREEN_QUOTES_SET4_A");
                quotes[1] = getBinHash((char*)"LOADSCREEN_QUOTES_SET4_A_1");
                quotes[2] = getBinHash((char*)"LOADSCREEN_QUOTES_SET4_B");
                quotes[3] = getBinHash((char*)"LOADSCREEN_QUOTES_SET4_B_1");
                quotes[4] = getBinHash((char*)"LOADSCREEN_QUOTES_SET4_C");
                quotes[5] = getBinHash((char*)"LOADSCREEN_QUOTES_SET4_C_1");
                break;
            case 5:
                quotes[0] = getBinHash((char*)"LOADSCREEN_QUOTES_SET5_B");
                quotes[1] = getBinHash((char*)"LOADSCREEN_QUOTES_SET5_C");
                quotes[2] = getBinHash((char*)"LOADSCREEN_QUOTES_SET5_C_1");
                quotes[3] = getBinHash((char*)"LOADSCREEN_QUOTES_SET5_D");
                quotes[4] = getBinHash((char*)"LOADSCREEN_QUOTES_SET5_E");
                quotes[5] = getBinHash((char*)"LOADSCREEN_QUOTES_SET5_E_1");
                break;
            case 6:
                quotes[0] = getBinHash((char*)"LOADSCREEN_QUOTES_SET6_A");
                quotes[1] = getBinHash((char*)"LOADSCREEN_QUOTES_SET6_B");
                quotes[2] = getBinHash((char*)"LOADSCREEN_QUOTES_SET6_C");
                quotes[3] = getBinHash((char*)"LOADSCREEN_QUOTES_SET6_D");
                quotes[4] = getBinHash((char*)"LOADSCREEN_QUOTES_SET6_E");
                quotes[5] = getBinHash((char*)"LOADSCREEN_QUOTES_SET6_F");
                break;
            }



        }


        void* quotesDetourReturn;
        __declspec(naked) void QuotesDetour() {
            __asm {
                push eax;
                mov eax, dword ptr[esp + 0x8];
                mov quotes, eax;
                push ebx;
                push ecx;
                push edx;
                call RandomizeQuotes;
                pop edx;
                pop ecx;
                pop ebx;
                pop eax;
                jmp quotesDetourReturn;
            }
        }



    } //quotes TODO broken*/

    //some day maybe
    namespace regionCops {

        void __cdecl printPreset(UINT* preset) { //using UINT* to display as hex
            //    cout << "presetride read: " << preset << "\n";
        }
        void* interceptPresetrideSpawnReturn;
        __declspec(naked) void interceptPresetrideSpawn() {
            __asm {
                push eax;
                push ebx;
                push edx;
                push ecx;
                call printPreset;
                pop ecx;
                pop edx;
                pop ebx;
                pop eax;
                PUSH       EAX
                    PUSH       ECX
                    PUSH       0x27e73952
                    jmp interceptPresetrideSpawnReturn;
            }
        }

        void printCopFcn() {
            std::cout << "cop related function (?) entered \n";
        }

        void* copPresetTestReturn;
        __declspec(naked) void copPresetTest() {
            __asm {
                PUSH       0x0
                PUSH       0xEA91BC7F;
                LEA        ECX, [ESP + 0x10]
                    push eax;
                push ebx;
                push ecx;
                push edx;
                call printCopFcn;
                pop edx;
                pop ecx;
                pop ebx;
                pop eax;
                jmp copPresetTestReturn;
            }
        }

        void* copPresetTest2Return;
        __declspec(naked) void copPresetTest2() {
            __asm {
                PUSH       0x08FAC0E7;
                LEA        ECX, [ESP + 0x44]
                    MOV        dword ptr[ESP + 0x5c], 0x0


                    push eax;
                push ebx;
                push ecx;
                push edx;
                call printCopFcn;
                pop edx;
                pop ecx;
                pop ebx;
                pop eax;
                jmp copPresetTestReturn;
            }
        }

        void* copPresetTest3Return;
        __declspec(naked) void copPresetTest3() {
            __asm {
                PUSH       0x0
                PUSH       0xEA91BC7F;
                LEA        ECX, [ESP + 0x10]
                    push eax;
                push ebx;
                push ecx;
                push edx;
                call printCopFcn;
                pop edx;
                pop ecx;
                pop ebx;
                pop eax;
                jmp copPresetTestReturn;
            }
        }

    }



    //UC 1.18
    auto VehicleCustomizations__ReadFrom = (void(__fastcall*)(void* VehicleCustomizations, DWORD edx, void* RideInfo)) 0x00856750;
    auto VehicleCustomizations__ReadFrom_presetride = (void(__fastcall*)(void* VehicleCustomizations, DWORD edx, Attrib::Gen::presetride * presetride)) 0x008552b0;
    auto VehicleCustomizations__constructor = (void(__fastcall*)(void* VehicleCustomizations)) 0x00513350;
    auto VehicleCustomizations__WriteTo = (void(__fastcall*)(void* VehicleCustomizations, DWORD edx, void* RideInfo)) 0x008560d0;
    auto FECarHeaven_GetRideInfo = (void* (__fastcall*)(DWORD FECarHeaven)) 0x005cf280;
    auto FECarHeaven__SetRideInfo = (void(__fastcall*)(DWORD FECarHeaven, DWORD edx, void* RideInfo)) 0x005cf0a0;
    auto RideInfo__Init = (void* (__fastcall*)(void* RideInfo, DWORD edx, int CarType, DWORD CarRenderUsage, DWORD param_3, DWORD param_4, int param_5, int param_6)) 0x00851b60;
    DWORD VinylSystem__VinylManager = 0x01270694;


    void DoReplacePresetRide(char* presetName) {

        void* RideInfo = ucetesting::FECarHeaven_GetRideInfo(*FECarHeaven);

        //started crashing in render thread ???
        unsigned char VehCustBuf[0x9ec];
        unsigned char* VehicleCustomizations = VehCustBuf;

        Attrib::Gen::presetride presetride;
        Attrib::Gen::presetride::constructor(&presetride, 0, getVltHash(presetName), 0);

        if (presetride.mCollection != NULL) {
            //RideInfo__Init = 0x00851b60 ??
            //BIN hash needed
            VehicleCustomizations__constructor(VehicleCustomizations);
            VehicleCustomizations__ReadFrom_presetride(VehicleCustomizations, 0, &presetride);
            //*((int*)(Attrib::Instance::GetAttributePointer(&presetride, 0, getVltHash("CarType"), 0)) + 1) //WRONG
            RideInfo__Init(RideInfo, 0, *(int*)(VehicleCustomizations + 0x9d0), 0, 0, 0, 0, 0);
            VehicleCustomizations__WriteTo(VehicleCustomizations, 0, RideInfo);
            FECarHeaven__SetRideInfo(*FECarHeaven, 0, RideInfo);
        }

        Attrib::Instance::destructor(&presetride);
    }

    void DoExportPresetRide(char* presetName) {

        unsigned char* RideInfo = (unsigned char*)ucetesting::FECarHeaven_GetRideInfo(*FECarHeaven);

        unsigned char VehCustBuf[0x9ec];
        unsigned char* VehicleCustomizations = VehCustBuf;

        VehicleCustomizations__constructor(VehicleCustomizations);
        VehicleCustomizations__ReadFrom(VehicleCustomizations, 0, RideInfo);

        using namespace AttribEditor;
        if (!modscriptInitialized) initializeModscript();

        {
            char CarType[64];
            snprintf(CarType, sizeof(CarType), "%s", GetCarTypeInfoFromHash(*(int*)(VehicleCustomizations + 0x9d0))->CarTypeName);
            //snprintf(CarType, sizeof(CarType), "%s", GetCarTypeInfoFromHash(*(int*)(RideInfo + 0x0)));
            for (int i = 0; i < sizeof(CarType); i++) {
                CarType[i] = std::tolower(CarType[i]);
            }

            modscript << "\n# PRESET RIDE EXPORT - " << presetName << " - " << CarType << " \n# PLEASE FILL IN THE TIER !\n\n";
            modscript << "add_node presetride " << presetName << "\n";
            modscript << "update_field presetride " << presetName << " Tier 1\n";

            modscript << "add_field presetride " << presetName << " CarType\n";
            modscript << "update_field presetride " << presetName << " CarType Class pvehicle\n";
            modscript << "update_field presetride " << presetName << " CarType Collection " << CarType << "\n";
            //printf("CarType: 0x%08x\n", getVltHash(CarType));

            char BINPresetName[64];
            snprintf(BINPresetName, sizeof(BINPresetName), "%s", presetName);
            for (int i = 0; i < sizeof(BINPresetName); i++) {
                BINPresetName[i] = std::toupper(BINPresetName[i]);
            }
            modscript << "update_field presetride " << presetName << " PresetName " << BINPresetName << "\n";
            modscript << "update_field presetride " << presetName << " PresetCar 0x" << (DWORD*)getBinHash(BINPresetName) << "\n";
        }

        //printf("BluePrintType: %d\n", *(int*)(VehicleCustomizations + 0x4a4)); //unused in uc
        //printf("KitType: %d\n", *(int*)(VehicleCustomizations + 0x4a8));
        //printf("KitNum: %d\n", *(int*)(VehicleCustomizations + 0x4ac));
        modscript << "update_field presetride " << presetName << " BluePrint " << *(int*)(VehicleCustomizations + 0x4a4) << "\n";
        modscript << "update_field presetride " << presetName << " KitType " << *(int*)(VehicleCustomizations + 0x4a8) << "\n";
        modscript << "update_field presetride " << presetName << " KitNumber " << *(int*)(VehicleCustomizations + 0x4ac) << "\n";
        modscript << "update_field presetride " << presetName << " RideHeight " << *(float*)(VehicleCustomizations + 0x4b0) << "\n";

        //printf("BluePrintType: %d\n", *(int*)(RideInfo + 0x1b14)); //unused in uc
        //printf("KitType: %d\n", *(int*)(RideInfo + 0x1b0c));
        //printf("KitNum: %d\n", *(int*)(RideInfo + 0x1b10));
        //modscript << "update_field presetride " << presetName << " BluePrint " << *(int*)(RideInfo + 0x1b14) << "\n";
        //modscript << "update_field presetride " << presetName << " KitType " << *(int*)(RideInfo + 0x1b0c) << "\n";
        //modscript << "update_field presetride " << presetName << " KitNumber " << *(int*)(RideInfo + 0x1b10) << "\n";
        //modscript << "update_field presetride " << presetName << " RideHeight " << *(float*)(RideInfo + 0xe4c) << "\n";

        modscript << "update_field presetride " << presetName << " Livery -1\n";

        if (*(int*)(VehicleCustomizations + 0x9d4) != 1) {
            modscript << "add_field presetride " << presetName << " VinylFinish\n";
            modscript << "update_field presetride " << presetName << " VinylFinish " << *(int*)(VehicleCustomizations + 0x9d4) << "\n";
        }
        //if (*(int*)(RideInfo + 0x8) != 1) {
        //    modscript << "add_field presetride " << presetName << " VinylFinish\n";
        //    modscript << "update_field presetride " << presetName << " VinylFinish " << *(int*)(RideInfo + 0x8) << "\n";
        //}


        int attribSlotIdx = 0;

        //parts
        {
            VehicleCustomizations::InstalledPart* vehCustParts = (VehicleCustomizations::InstalledPart*)(VehicleCustomizations + 0x34);
            for (int i = 0; i < 115; i++) {
                if (vehCustParts[i].part_key != -1) {
                    attribSlotIdx++;
                }
            }

            if (attribSlotIdx > 0) modscript << "add_field presetride " << presetName << " Parts " << attribSlotIdx << "\n";
            attribSlotIdx = 0;
            for (int i = 0; i < 115; i++) {
                if (vehCustParts[i].part_key != -1) {
                    modscript << "update_field presetride " << presetName << " Parts[" << attribSlotIdx << "] SlotID " << i << "\n";
                    modscript << "update_field presetride " << presetName << " Parts[" << attribSlotIdx << "] PartClassKey car_part\n";
                    modscript << "update_field presetride " << presetName << " Parts[" << attribSlotIdx << "] PartCollectionKey 0x" << (DWORD*)(vehCustParts[i].part_key) << "\n";
                    modscript << "update_field presetride " << presetName << " Parts[" << attribSlotIdx << "] KitNumber " << vehCustParts[i].kit_num << "\n";
                    attribSlotIdx++;
                }
            }
        }


        //paints
        {
            bool* customPaintsValid = (bool*)(VehicleCustomizations + 0x3cc);
            CarPaintRecordPacked* customPaints = (CarPaintRecordPacked*)(VehicleCustomizations + 0x3d8);
            char* partBaseMaterials = (char*)(VehicleCustomizations + 0x498);
            attribSlotIdx = 0;
            for (int i = 0; i < 12; i++) {
                if (customPaintsValid[i]) attribSlotIdx++;
            }

            if (attribSlotIdx > 0) modscript << "add_field presetride " << presetName << " Paints " << attribSlotIdx << "\n";
            attribSlotIdx = 0;
            for (int i = 0; i < 12; i++) {
                if (customPaintsValid[i]) {
                    customPaints[i];
                    modscript << "update_field presetride " << presetName << " Paints[" << attribSlotIdx << "] 1 " << i << "\n"; //SlotID
                    modscript << "update_field presetride " << presetName << " Paints[" << attribSlotIdx << "] 2 car_paint_group\n";
                    modscript << "update_field presetride " << presetName << " Paints[" << attribSlotIdx << "] 3 0x" << (DWORD*)(customPaints[i].group) << "\n";
                    //4 stays zero (pointer)
                    modscript << "update_field presetride " << presetName << " Paints[" << attribSlotIdx << "] 5 0x" << (DWORD*)(customPaints[i].hue) << "\n";
                    modscript << "update_field presetride " << presetName << " Paints[" << attribSlotIdx << "] 6 0x" << *(DWORD**)(((int)&customPaints[i]) + 8) << "\n"; //saturation
                    modscript << "update_field presetride " << presetName << " Paints[" << attribSlotIdx << "] 7 " << (customPaints[i].variance) << "\n";
                    modscript << "update_field presetride " << presetName << " Paints[" << attribSlotIdx << "] 8 " << (int)(partBaseMaterials[i]) << "\n";
                    attribSlotIdx++;
                }
            }
        }


        //removed parts
        {
            int* removedParts = (int*)(VehicleCustomizations + 0x9dc);
            attribSlotIdx = 0;
            for (int i = 0; i < 4; i++) {
                if (removedParts[i] != -1) attribSlotIdx++;
            }

            if (attribSlotIdx > 0) modscript << "add_field presetride " << presetName << " RemovedParts " << attribSlotIdx << "\n";
            attribSlotIdx = 0;
            for (int i = 0; i < 4; i++) {
                if (removedParts[i] != -1) {
                    modscript << "update_field presetride " << presetName << " RemovedParts[" << attribSlotIdx << "] " << removedParts[i] << "\n";
                    attribSlotIdx++;
                }
            }
        }


        //autosculpt
        {
            unsigned char* morphValues = (unsigned char*)(VehicleCustomizations + 0x798);
            attribSlotIdx = 0;
            for (int i = 0; i < 40; i++) {
                //if (28 <= i && i <= 37) continue; //skip windtunnel
                if (morphValues[11 * i + 0] != 0 || morphValues[11 * i + 1] != 0 || morphValues[11 * i + 2] != 0 || morphValues[11 * i + 3] != 0
                    || morphValues[11 * i + 4] != 0 || morphValues[11 * i + 5] != 0 || morphValues[11 * i + 6] != 0 || morphValues[11 * i + 7] != 0
                    || morphValues[11 * i + 8] != 0 || morphValues[11 * i + 9] != 0 || morphValues[11 * i + 10] != 0)
                    attribSlotIdx++;
            }

            if (attribSlotIdx > 0) modscript << "add_field presetride " << presetName << " Autosculpt " << attribSlotIdx << "\n";
            attribSlotIdx = 0;
            for (int i = 0; i < 40; i++) {
                //if (28 <= i && i <= 37) continue; //skip windtunnel
                if (morphValues[11 * i + 0] != 0 || morphValues[11 * i + 1] != 0 || morphValues[11 * i + 2] != 0 || morphValues[11 * i + 3] != 0
                    || morphValues[11 * i + 4] != 0 || morphValues[11 * i + 5] != 0 || morphValues[11 * i + 6] != 0 || morphValues[11 * i + 7] != 0
                    || morphValues[11 * i + 8] != 0 || morphValues[11 * i + 9] != 0 || morphValues[11 * i + 10] != 0) {

                    modscript << "update_field presetride " << presetName << " Autosculpt[" << attribSlotIdx << "] RegionID " << i << "\n";
                    for (int j = 0; j < 11; j++) if (morphValues[11 * i + j] != 0) {
                        modscript << "update_field presetride " << presetName << " Autosculpt[" << attribSlotIdx << "] Zone" << j + 1 << " " << (float)(morphValues[11 * i + j]) / 100.0f << "\n";
                    }
                    attribSlotIdx++;
                }
            }
        }


        //vinyl layers
        {
            int* numVinylLayers = (int*)(VehicleCustomizations + 0x670);
            PackedVinylLayer* vinylLayers = (PackedVinylLayer*)(VehicleCustomizations + 0x4b4);
            UINT* mirrorBits = (UINT*)(VehicleCustomizations + 0x66c);

            attribSlotIdx = 0; //reusing for vinyl mirror bits
            if (*numVinylLayers > 0) modscript << "add_field presetride " << presetName << " VinylLayers " << *numVinylLayers << "\n";

            for (int i = 0; i < *numVinylLayers; i++) {
                //get hash from VinylSystem::VinylManager
                //why did they have to inline the function...
                if (-1 < vinylLayers[i].vinylPart && vinylLayers[i].vinylPart < *(DWORD*)(VinylSystem__VinylManager + 0xc)) {
                    //printf("Vinyl layer at %X\n", &vinylLayers[i]);

                    //key
                    //modscript << "update_field presetride " << presetName << " VinylLayers[" << attribSlotIdx << "] 1 0x" << (DWORD*)((*(DWORD**)(VinylSystem__VinylManager + 8))[vinylLayers[i].vinylPart * 2]) << "\n";

                    //now the rest... gonn pack it then commit war crimes (vlted)
                    DWORD dat[7];
                    int data = (int)dat;

                    //printf("Vinyl part idx %d, hash %08x\n", vinylLayers[i].vinylPart, (*(DWORD**)(VinylSystem__VinylManager + 8))[vinylLayers[i].vinylPart * 2]);
                    *(DWORD*)data = (*(DWORD**)(VinylSystem__VinylManager + 8))[vinylLayers[i].vinylPart * 2];
                    //printf("%s\n", (*mirrorBits & (1 << (attribSlotIdx & 0x1f))) != 0 ? "Is mirrored" : "Not mirrored");
                    *(bool*)(data + 4) = (*mirrorBits & (1 << (attribSlotIdx & 0x1f))) != 0;

                    //printf("tx = %d, ty = %d\n", vinylLayers[i].transform.translationX, vinylLayers[i].transform.translationY);
                    *(INT16*)(data + 6) = vinylLayers[i].transform.translationX;
                    *(INT16*)(data + 8) = vinylLayers[i].transform.translationY;
                    *(INT8*)(data + 10) = vinylLayers[i].transform.rotation;
                    *(INT8*)(data + 11) = vinylLayers[i].transform.scaleX;
                    *(INT8*)(data + 12) = vinylLayers[i].transform.scaleY;
                    *(bool*)(data + 13) = vinylLayers[i].transform.proportionalScale;
                    *(INT8*)(data + 14) = vinylLayers[i].transform.shear;

                    for (int col = 0; col < 4; col++) {
                        *(UINT8*)(data + 16 + 3 * col) = vinylLayers[i].colors[col].swatch;
                        *(UINT8*)(data + 17 + 3 * col) = vinylLayers[i].colors[col].saturation;
                        *(UINT8*)(data + 18 + 3 * col) = vinylLayers[i].colors[col].brightness;
                    }

                    for (int i = 0; i < 7; i++) {
                        modscript << "update_field presetride " << presetName << " VinylLayers[" << attribSlotIdx << "] " << (i + 1) << " 0x" << ((DWORD**)data)[i] << "\n";
                    }

                }

                attribSlotIdx++;
            }
        }


        //ignore decal layers (unsupported by vlted)

        modscript.flush();
    }


    namespace DebugCarTestHelpers {

        void __cdecl FETreeData__GetChildren_wrapper_DebugCarTest(DWORD menuid, bNode* children) {
            FETreeData__GetChildren(menuid, children);
            AddFETreeDataNode(0x99, 0x76b8d537, *children);
        }

        //TODO change HandleOptionSelected
        //TODO all StateManager stuff

		auto FUN_0054a930 = (void(__fastcall*)(FEStateManager * FEOptions, DWORD edx, void* stateManager, int param_3)) 0x0054a930;

        void __stdcall FEPause_HandleOptSel_DebugCarTest(FEStateManager* FEOptions) {
            //printf("DebugCarTest selected\n");
			FEDebugCarTestStateManager::Init();
            FEOptions->mSubState = 3;
            //DAT_835aff30 = 0x19;
            //FEStateManager::OnClearStack(FEOptions);
            FUN_0054a930(FEOptions, 0, *TheDebugCarTestStateManager, 0x19);
		}

        DWORD FEPause_HandleOptSel_DetourReturn_default = 0x0058e679;
        DWORD FEPause_HandleOptSel_DetourReturn = 0x0058e68e;
        __declspec(naked) void FEPause_HandleOptSel_Detour() {
            __asm {
                cmp eax, 0x7a; //new option
				je DebugCarTestSelected;

				lea ecx, [esp + 0x14];
                push ecx;
                push ebp;
                jmp FEPause_HandleOptSel_DetourReturn_default;

            DebugCarTestSelected:
                pushad;
                push esi;
                call FEPause_HandleOptSel_DebugCarTest;
                popad;
                jmp FEPause_HandleOptSel_DetourReturn;
            }
		}


        void Inject() {
            switch (CURRENT_GAME_VERSION) {
                case UC_1_21:
                    //debug car test
                    utils::call(0x00583aa7, FETreeData__GetChildren_wrapper_DebugCarTest);

                    //menu
					utils::jump(0x0058e673, FEPause_HandleOptSel_Detour);
					break;
            }
        }
    }

    //nothing left
    namespace imGuiStuff {



        //char* debugCarName = NULL;
        //char* debugPresetName = NULL;

        auto _IList_Find = (void* (__fastcall*)(DWORD list, DWORD edx, DWORD func))0x004a0170;
        auto ListableSet_IVehicle_Next = (void* (__fastcall*)(void* list, DWORD edx, DWORD func))0x00453f00;

        void ImGuiFrame()
        {
            
            if (CURRENT_GAME_VERSION == UC_1_21) {
                if (ImGui::Begin("vehicle cheats/stuff")) {
                    ImGui::Text("VERY UNSTABLE !!! Reduce to disable");
                    DWORD* hasVehicles = (DWORD*)0x012fa3ec;
                    DWORD** IVehicleList = (DWORD**)0x012fa3e4;
                    if (*hasVehicles) {
                        void* IVehicle = (void*)**IVehicleList;

                        while (IVehicle) {
                            void* IAttachmentSystem = _IList_Find(((DWORD*)IVehicle)[1], 0, 0x00450420); //IAttachmentSystem::_IIDName
                            DWORD PVehicle = (DWORD)IVehicle - 0xB8;
                            Attrib::Gen::pvehicle* attributes = (Attrib::Gen::pvehicle*)(PVehicle + 0xd0);
                            auto IVeh_vt = *(IVehicle::vftable**)IVehicle;
                            auto IAtt_vt = *(IAttachmentSystem::vftable**)IAttachmentSystem;

                            ImGui::PushID(PVehicle);
                            if (ImGui::TreeNodeEx((char*)attributes->mLayoutPtr->CollectionName)) {
                                ImGui::Text("Off-Screen Time: %f", IVeh_vt->GetOffscreenTime(IVehicle));
                                ImGui::Text("On-Screen Time: %f", IVeh_vt->GetOnScreenTime(IVehicle));
                                byte forceStop = IVeh_vt->GetForceStop(IVehicle);
                                if (ImGui::InputScalar("Force Stop", ImGuiDataType_U8, &forceStop)) {
                                    if (forceStop) IVeh_vt->ForceStopOn(IVehicle, 0, forceStop);
                                    else IVeh_vt->ForceStopOff(IVehicle, 0, forceStop);
                                }
                                float speed = IVeh_vt->GetSpeed(IVehicle);
                                if (ImGui::InputFloat("Speed", &speed)) IVeh_vt->SetSpeed(IVehicle, 0, speed);
                                bool animating = IVeh_vt->IsAnimating(IVehicle);
                                if (ImGui::Checkbox("Animating", &animating)) IVeh_vt->SetAnimating(IVehicle, 0, animating);
                                {
                                    static char cbuf[128];
                                    ImGui::InputText("##flashheadlightscollectionkey", cbuf, sizeof(cbuf));
                                    if (ImGui::Button("Flash Headlights")) IVeh_vt->FlashHeadlights(IVehicle, 0, getVltHashTextOrHex(cbuf));
                                }

                                if (ImGui::TreeNodeEx("Doors", ImGuiTreeNodeFlags_DefaultOpen)) {
                                    static float doors[4];
                                    if (ImGui::SliderFloat("Door Left Opening Percent", &doors[0], 0.0f, 100.0f)) IAtt_vt->SetCarDoorOpenPercent(IAttachmentSystem, 0, 0, doors[0]);
                                    if (ImGui::SliderFloat("Door Right Opening Percent", &doors[1], 0.0f, 100.0f)) IAtt_vt->SetCarDoorOpenPercent(IAttachmentSystem, 0, 1, doors[1]);
                                    if (ImGui::SliderFloat("Door Rear Left Opening Percent", &doors[2], 0.0f, 100.0f)) IAtt_vt->SetCarDoorOpenPercent(IAttachmentSystem, 0, 2, doors[2]);
                                    if (ImGui::SliderFloat("Door Rear Right Opening Percent", &doors[3], 0.0f, 100.0f)) IAtt_vt->SetCarDoorOpenPercent(IAttachmentSystem, 0, 3, doors[3]);

                                    ImGui::TreePop();
                                }





                                ImGui::TreePop();
                            }

                            ImGui::PopID();

                            IVehicle = ListableSet_IVehicle_Next(((DWORD*)IVehicle) + 2, 0, 0); //eVehicleList::VEHICLE_ALL
                        }
                    }
                }

                ImGui::End();
            }


            //Autosculpt menu

        //    if (*FEAutosculptScreen != 0) {
        //
        //        auto part = *(DWORD*)(*FEAutosculptScreen + 0xb0);
        //
        //        auto numAutosculptZones = *(DWORD*)(*FEAutosculptScreen + 0xc0);
        //
        //        ImGui::Begin("Autosculpt Menu");
        //        ImGui::Text("%d Autosculpt Zones", numAutosculptZones);
        //        ImGui::Text(getLocalizedString( ((UINT(__fastcall*)(DWORD)) ((*(DWORD**)part)[7])) (part) )); //part name
        //
        //        ImGuiTabBarFlags tab_bar_flags = ImGuiTabBarFlags_None;
        //        if (ImGui::BeginTabBar("AutosculptTabs", tab_bar_flags))
        //        {
        //            for (int tabIdx = 0; tabIdx < *(DWORD*)(*FEAutosculptScreen + 0xbc); tabIdx++) {
        //                if (ImGui::BeginTabItem(*(char**)(*FEAutosculptScreen + 0xd0 + 4*tabIdx)))
        //                {
        //
        //                    *(DWORD*)(*FEAutosculptScreen + 0xb4) = *(DWORD*)(*FEAutosculptScreen + 0xc4 + 4 * tabIdx);
        //
        //                    char buf[64];
        //                    for (int i = 0; i < numAutosculptZones; i++) {
        //                        sprintf_s(buf, "CUST_AUTOSCULPT_ZONE%d", i + 1);
        //                        ImGui::Text(getLocalizedString(getBinHash(buf)));
        //                        ImGui::PushID(i);
        //                        ImGui::SliderFloat("", (float*)(part + ((*(DWORD*)(*FEAutosculptScreen + 0xb4) + 1) * 0xb + i) * 4), 0.0f, 1.0f);
        ////                        ImGui::SliderFloat("", (float*)(part + ((*(DWORD*)(*FEAutosculptScreen + 0xc4 + 4*tabIdx) + 1) * 0xb + i) * 4), 0.0f, 1.0f);
        //                        ImGui::PopID();
        //                    }
        //
        //
        //                    ImGui::EndTabItem();
        //                }
        //
        //
        //            }
        //            ImGui::EndTabBar();
        //        }
        //
        //        //pFVar1 = FEAutosculptScreen_012ab1b4;
        //        //FUN_005ccc10(&DAT_012ac348, 1);
        //        //AutosculptSelectablePart::3_SetZoneValue_005cd290
        //        //(pFVar1->autosculptPart_0xb0, pFVar1->selectedZone_0xb8, (float)autosculptValue,
        //        //    pFVar1->selectedPartOrKit_0xb4);
        //        //FUN_update_car_005d7840(&DAT_012ac348, '\0');
        //        //pFVar2 = get_FECarHeaven_005cc840();
        //        //pFVar2->field_0xac = 1;
        //
        //
        //        ImGui::End();
        //    }



            //OLD HACKY DEBUG CAR TEST
            //if (*FECarHeaven != NULL && CURRENT_GAME_VERSION == UC_1_21 && *DebugVehicleSelection != NULL) {
            //    if (*(DWORD*)TheDebugCarTestStateManager == NULL) FEDebugCarTestStateManager::Init();
            //}

            //if (*(DWORD*)TheDebugCarTestStateManager) {
            //    ImGui::Begin("FE Debug Car Test");
            //    if (debugPresetName != NULL) {
            //        ImGui::Text("Preset Name:");
            //        ImGui::SameLine();
            //        ImGui::Text(debugPresetName);
            //    }
            //    if (debugCarName != NULL) {
            //        ImGui::Text("Car Name:");
            //        ImGui::SameLine();
            //        ImGui::Text(debugCarName);
            //    }
            //    //if (0 <= *(DWORD*)(*(DWORD*)0x012ab164 + 0x74) && *(DWORD*)(*(DWORD*)0x012ab164 + 0x74) < 0x73) {
            //    if (0 <= (*TheDebugCarTestStateManager)->mCurSlot && (*TheDebugCarTestStateManager)->mCurSlot < 0x73) {
            //        ImGui::Text("Part ID:");
            //        ImGui::SameLine();
            //        ImGui::Text(((char**)0x0126f35c)[3 * (*TheDebugCarTestStateManager)->mCurSlot]);
            //    }
            //    //ImGui::InputInt("BodykitType", (int*)(*(DWORD*)0x012ab164 + 0x6c));
            //    //ImGui::InputInt("BodykitNumber", (int*)(*(DWORD*)0x012ab164 + 0x70));
            //    //ImGui::InputInt("CurrentCar", (int*)(*(DWORD*)0x012ab164 + 0x39e4));
            //    ImGui::InputInt("BodykitType", &(*TheDebugCarTestStateManager)->mCurBodyKitType);
            //    ImGui::InputInt("BodykitNumber", &(*TheDebugCarTestStateManager)->mCurBodyKitNumber);
            //    ImGui::InputInt("CurrentCar", &(*TheDebugCarTestStateManager)->mCurCarIndex);




            //    //static bool b = true;
            //    //if (ImGui::Checkbox("Hijack PhotoMode", &b)) {
            //    //    *(DWORD*)(0x00cbb290) = -1; //PhotoMode menu, normally 0x52
            //    //    *(DWORD*)(0x00cbb038) = 0x52; //DebugCarTest, normally 0x26
            //    //}
            //    //else {
            //    //    *(DWORD*)(0x00cbb290) = 0x52; //PhotoMode menu, normally 0x52
            //    //    *(DWORD*)(0x00cbb038) = 0x26; //DebugCarTest, normally 0x26
            //    //}
            //    //if (ImGui::Button("ScrollNextCar")) ((void(__cdecl*)()) 0x0058b4b0)();
            //    //if (ImGui::Button("ScrollNextCarSlot")) ((void(__cdecl*)()) 0x0057f360)();
            //    //if (ImGui::Button("ScrollNextPresetRide")) ((void(__cdecl*)()) 0x0059a150)();
            //    //if (ImGui::Button("ScrollNextBodyKitType")) ((void(__cdecl*)()) 0x00569a10)();
            //    //if (ImGui::Button("ScrollNextPart")) ((void(__cdecl*)()) 0x005723d0)();
            //    //if (ImGui::Button("ScrollNextKit")) ((void(__cdecl*)()) 0x005723f0)();
            //    //if (ImGui::Button("ScrollNextBodyKitNumber")) ((void(__cdecl*)()) 0x00569a50)();
            //    ImGui::End();
            //} //FEDebugCarTest fuckeries
        }






        ////for debug car test
        //DWORD __fastcall FeScreenManagerGetScreen_spoof(DWORD this_, DWORD edx, DWORD menuID) {
        //    return 0x012ab1c4;
        //}
        //void __stdcall SetDebugCarName2(char* p1, char* p2) {
        //    debugCarName = p1;
        //    debugPresetName = p2;
        //}
        //void __stdcall SetDebugCarName1(char* p1) {
        //    debugCarName = p1;
        //    debugPresetName = NULL;
        //}

    }

    //todo ?
    namespace brokenIdleCam {


        int lastMovement = 0;
        int camBackup = -1;

        int idleCamera = 5; //Staging/StagingSplit
        float idleCameraTimeout = 5.0f;

        auto EventSys__Event__Allocate = (DWORD(__cdecl*)(int size, int)) 0x0052c9b0;
        auto EHudFadeOff__constructor = (void(__fastcall*)(DWORD this_, DWORD, DWORD))0x0064daa0;
        auto LocalPlayer__SetHud = (void(__fastcall*)(DWORD this_, DWORD, DWORD)) 0x007896e0;


        auto CDActionDrive__Update_004d7490 = (void(__fastcall*)(DWORD this_, DWORD edx, DWORD time)) 0x004d7490;
        void __fastcall CDActionDrive__Update_wrapper(DWORD this_, DWORD edx, DWORD time) {
            if (*(float*)(*(DWORD*)(this_ + 0x34) + 0x78) < 0.1 &&
                *(float*)(*(DWORD*)(this_ + 0x34) + 0x7c) < 0.1 &&
                *(float*)(*(DWORD*)(this_ + 0x34) + 0x80) < 0.1) {
                //std::cout << "not moving all that much!!! " << (*timer_world - lastMovement) * 0.00025 << endl;

                if (camBackup == -1 && (*timer_world - lastMovement) * 0.00025 > idleCameraTimeout) {
                    //std::cout << "\n\n\nSWITCHING CAM\n\n\n";
                    (*DALOptions)->vftable->GetInt(*DALOptions, 0, DAL_OPTIONS_CAMERA, &camBackup, -1, -1, -1);
                    (*DALOptions)->vftable->SetInt(*DALOptions, 0, DAL_OPTIONS_CAMERA, idleCamera, -1, -1, -1);

                    //auto _pEVar26 = EventSys__Event__Allocate(0xc, 0);
                    //if (_pEVar26 != NULL) {
                    //    EHudFadeOff__constructor(_pEVar26, 0, 1);
                    //}
                    LocalPlayer__SetHud(*(DWORD*)0x012faa50, 0, 0);
                }
            }
            else {
                lastMovement = *timer_world;
                if (camBackup != -1) {
                    (*DALOptions)->vftable->SetInt(*DALOptions, 0, DAL_OPTIONS_CAMERA, camBackup, -1, -1, -1);
                    LocalPlayer__SetHud(*(DWORD*)0x012faa50, 0, 1);
                    camBackup = -1;
                }
            }

            CDActionDrive__Update_004d7490(this_, edx, time);
        }

    }

    //nothing
    namespace misc {
        //DWORD GCareerHub;
        //auto GHub_function = (void* (__fastcall*)(DWORD GHub)) 0x005f25a0; //0x006054e0;
        // 0x005f25a0 = force save

        //DWORD GGameStatus = 0x012f7e34;




        void testFunction() {
            std::cout << "Test function called ! \a\n";
            //GHub_function(GCareerHub);

            //*DebugSwitchCar = 1;
            //forceSpecificCar = (char*)"nis_350_z_05";




            //DWORD PlayerPVehicle = GetPlayerPVehicle();

            //_memccpy(_forceSpecificCar, *(char**)(*(DWORD*)(PlayerPVehicle + 0x1c) + 0x4), 0, 31);

            //for (int i = 0; i < 32; i++) {
            //    _forceSpecificCar[i] = std::tolower(_forceSpecificCar[i]);
            //}

            //cout << "Player PVehicle at : " << (DWORD*)PlayerPVehicle << "\n";
            //cout << "Class at : " << *(DWORD*)(PlayerPVehicle + 0x1c) << "\n";
            //cout << "Carname at : " << *(DWORD*)(*(DWORD*)(PlayerPVehicle + 0x1c) + 0x4) << "\n";
            //cout << "Carname : " << *(char**)(*(DWORD*)(PlayerPVehicle + 0x1c) + 0x4) << "\n";
            //cout << "Player car detected : " << _forceSpecificCar << "\n";
        }



        auto DALManager__GetInt = (bool(__fastcall*)(void* _this, DWORD, DWORD DALValue, int* out_ptr, int param_3, int param_4, int param_5)) 0x005031e0;

        void* TheDALManager = (void*)0x00cb7178;

        auto FEPerformanceStateManager__updateRideInfo = (void(__fastcall*)(FEPerformanceStateManager*))0x0053eb30;


        void __cdecl FEPerformanceStateManager__GetRoot(DWORD, bNode* node) {
            //TODO add perf tuning, packages and single parts back like vanilla

            AddFETreeDataNode(CARSLOTID_ENGINE_PACKAGE, "Engine", *node);
            AddFETreeDataNode(CARSLOTID_NITROUS_PACKAGE, "Nitrous Oxide", *node);
            AddFETreeDataNode(CARSLOTID_FORCED_INDUCTION_PACKAGE, "Forced Induction", *node);
            AddFETreeDataNode(CARSLOTID_SUSPENSION_PACKAGE, "Suspension", *node);
            AddFETreeDataNode(CARSLOTID_DRIVETRAIN_PACKAGE, "Drivetrain", *node);
            AddFETreeDataNode(CARSLOTID_BRAKE_PACKAGE, "Brakes (you won't need them, trust me)", *node);
            AddFETreeDataNode(CARSLOTID_TIRE_PACKAGE, "Tires", *node);
        }


        void __fastcall FEPerformanceStateManager__HandleOptionSelected(FEPerformanceStateManager* _this, DWORD edx, DWORD treeNodeID, DWORD, DWORD ePadButton) {
            if (*(DWORD*)(*FECarHeaven + 0x20) == 0) return; //FECarHeaven->mCarState

            bNode local_14;
            local_14.next = &local_14;
            local_14.prev = &local_14;

            int cash;
            DALManager__GetInt(TheDALManager, 0, 6007, &cash, -1, -1, -1);

            if (CAR_SLOT_ID::CARSLOTID_FIRST_NONRENDER <= treeNodeID && treeNodeID <= CAR_SLOT_ID::CARSLOTID_LAST_NONRENDER) {
                //new method like in visuals menu

                bTList_destructor(&_this->mPartList.HeadNode);
                FEAftermarketMenu::StandardSelectablePart__GetPartsList(CARSLOTID_DRIVETRAIN_PACKAGE, &_this->mPartList.HeadNode, 0, 0);
                _this->mCurrentUpgrade = FEPerformanceStateManager::UPGRADE_DRIVETRAIN;
                FEPerformanceStateManager__updateRideInfo(_this);

                bNode* curPart = _this->mPartList.HeadNode.next;
                while (curPart != &_this->mPartList.HeadNode) {
                    ISelectablePart* part = (ISelectablePart*)((DWORD)curPart - 4);
                    AddFETreeDataNode(part->__vt->GetSlotId(part), getLocalizedString(part->__vt->GetHALIDHash(part)), local_14);
                    curPart = curPart->next;
                }

                //FETreeData::GetChildren_00583090(treeNodeID, &local_14.HeadNode);
                FE__AptMenuTree__AddLevel(FEScreenManager__GetScreen(*FEScreenManager, 0, 0x28), 0, &local_14, 0);

                bTList_destructor(&local_14);
                return;
            }






        }


        void __fastcall FEPerformanceStateManager__HandleOptionHighlighted(FEPerformanceStateManager* _this, DWORD edx, DWORD treeNodeID, DWORD, DWORD ePadButton) {

        }


        int __fastcall DetermineHudFeatures_spoof(DWORD, DWORD, DWORD) {
            return kTachometer 
                | kRVM //doesnt do anything
                | kNitrous
                | kSpeedbreakerMeter
                | kRadarDetector
                | kRaceOverMessage
                | kGenericMessage
                | kAutoSaveIcon
                | kRaceInformation //time and % complete
                | kPursuitInformation //busted/evade bar
                | kDistanceInformation //highway battle thing
                | kStylePoints
                //| kCopsAndRobbers //crash
                | kLeaderboard //nothing in freeroam
                //| kMissionLeaderboard //crash
                | kFadeToBlack
                | kTimeExtension
                | kWrongWay
                | kMinimap
                | kEventZone
                | k321Go
                | kSplitTime
                | kHeatMeter
                //| kDamageMeter //needs GMissionStatus
                | kXPCelebrationFlasher
                | kInfractions //property destroyed and such
                | kCellphone
                ;
        }
    }


    //TODO will maybe work better through autosculpt screen ?
    namespace rideHeightDrop {

        void __cdecl FETreeData__GetChildren_wrapper_RideHeight(DWORD menuid, bNode* children) {
            FETreeData__GetChildren(menuid, children);
            AddFETreeDataNode(0x99, "Ride Height Drop", *children); //0x99 is VisualExhaust so thats ok
        }
        
        DWORD* FEOptionsScreen = (DWORD*)0;
        auto FE__AptMenuTree__AddScreenLevel = (void (__fastcall*)(DWORD FEScreenManager, DWORD edx, DWORD)) 0;
        void __fastcall ShowRideHeightScreen(FEStateManager* _this) {
            //Apt will automatically initialize the screen, that's nice

            FE__AptMenuTree__AddScreenLevel(FEScreenManager__GetScreen(*FEScreenManager, 0, 0x28), 0, 0); //TreeMenu is 0x27 ??? what happened here
            _this->__vt->Push(_this, 0, Options, 0, 0);

        }

        DWORD FECarsStateManager_HandleOptSel_detour_default, FECarsStateManager_HandleOptSel_detour_skip;
        __declspec(naked) void FECarsStateManager_HandleOptSel_detour() {
            __asm {

                cmp eax, 0x99-140; //adjust to previous calculations
                je newnode;

                lea eax, [esp + 0x10];
                push eax;
                jmp FECarsStateManager_HandleOptSel_detour_default;

            newnode:
                mov ecx, esi;
                call ShowRideHeightScreen;
                jmp FECarsStateManager_HandleOptSel_detour_skip;
            }
        }

        auto FE__FEOptionsScreen__CreateItem = (void(__fastcall*)(DWORD FEOptionsScreen, DWORD edx, DWORD widget_type, char** names, int num_options, int param_4, int selected)) 0;
        DWORD* FECarsStateManager;
        void FEOptionsScreen_Extension() {
            if (*FECarsStateManager) {
                FE__FEOptionsScreen__CreateItem(*FEOptionsScreen, 0, 1, (char**) &"Ride Height Drop", 100, 2, 0);
                *(DWORD*)(*FEOptionsScreen + 0x84) = 0; //mSelection
                *(DWORD*)(*FEOptionsScreen + 0x88) = 0; //mTempSelection
            }
        }

        DWORD sMethod_GetData_return;
        __declspec(naked) void sMethod_GetData_detour() {
            __asm {
                call FEOptionsScreen_Extension;

                mov ECX, dword ptr[ESP + 0x1bc];
                jmp sMethod_GetData_return;
            }
        }

        void Inject() {
            switch (CURRENT_GAME_VERSION) {
            case UC_1_21:
                FE__AptMenuTree__AddScreenLevel = reinterpret_cast<decltype(FE__AptMenuTree__AddScreenLevel)>(0x00583140);
                utils::call(0x00589acb, FETreeData__GetChildren_wrapper_RideHeight);
                FECarsStateManager_HandleOptSel_detour_default = 0x00589aca;
                FECarsStateManager_HandleOptSel_detour_skip = 0x00589ae1;
                utils::jump(0x00589ac5, FECarsStateManager_HandleOptSel_detour);

                FE__FEOptionsScreen__CreateItem = (void(__fastcall*)(DWORD FEOptionsScreen, DWORD edx, DWORD widget_type, char** names, int num_options, int param_4, int selected)) 0x005865f0;
                FEOptionsScreen = (DWORD*)0x012aa190;
                FECarsStateManager = (DWORD*)0x012ab19c;
                sMethod_GetData_return = 0x005879f2;
                utils::jump(0x005879eb, sMethod_GetData_detour);
                break;
            }
        }

    }







    static UINT APT_AQUARIUS_MEDIUM;
    static UINT APT_AQUARIUS_MEDIUM_brk;
    static UINT APT_AQUARIUS_MEDIUM48;
    static UINT APT_AQUARIUS_EXTRABOLD;
    static UINT HELV_NEUE_STD_CN;
    static UINT HELV_NEUE_STD_CN_BLD;
    static UINT APT_AQUARIUS_EXTRABOLD_NUM;

    static FE::PAINTSLOTINFO allSlots[] = {
        {CARSLOTID_BODY, INVALID_PAINT_SLOT, "~CUST_PAINT_ALL_REGIONS"},
        {CARSLOTID_BODY, CUSTOM_PAINT_SLOT_BODY, "~CUST_SLOT_BODY"},
        {CARSLOTID_HOOD, CUSTOM_PAINT_SLOT_HOOD, "~CUST_SLOT_HOOD"},
        {CARSLOTID_BUMPER_FRONT, CUSTOM_PAINT_SLOT_BUMPER_FRONT, "~CUST_REGION_FRONT_BUMPER"},
        {CARSLOTID_WHEEL_FRONT, CUSTOM_PAINT_SLOT_RIMS_FRONT, "~CUST_SLOT_FRONT_WHEELS"},
        {CARSLOTID_WHEEL_REAR, CUSTOM_PAINT_SLOT_RIMS_REAR, "~CUST_SLOT_REAR_WHEELS"},
        {CARSLOTID_BUMPER_REAR, CUSTOM_PAINT_SLOT_BUMPER_REAR, "~CUST_REGION_REAR_BUMPER"},
        {CARSLOTID_SPOILER, CUSTOM_PAINT_SLOT_SPOILER, "~CUST_SLOT_SPOILER"},
        {CARSLOTID_ROLL_CAGE, CUSTOM_PAINT_SLOT_ROLLCAGE, "^Roll Cage"},
        {CARSLOTID_SKIRT_LEFT, CUSTOM_PAINT_SLOT_SIDESKIRT, "^Side Skirts" },
        {CARSLOTID_SIDEMIRROR_LEFT, CUSTOM_PAINT_SLOT_MIRROR, "^Mirrors"},
        {CARSLOTID_WINDOW_FRONT, CUSTOM_PAINT_SLOT_WINDOW_TINT, "^Windows"}
    };

    void(__cdecl* FUN_009ef390)(DWORD*, DWORD*);
    void __cdecl FUN_009ef390_wrapper(DWORD* p1, DWORD* p2) {
        if (p1 == NULL || p2 == NULL) {
            printf("UCE: Preventing a crash in the vinyl rasterizer\a\n");
            return;
        }
        FUN_009ef390(p1, p2);
    }

    void* __cdecl CopyTexture_memcpy_wrapperCPP(DWORD* stack, DWORD* _Dst, DWORD* _Src, size_t Size) {
        //DWORD local[1];
        //printf("CopyTexture local at %08X\n", &local);
        //auto stack = &(_Dst);
        //printf("CopyTexture param addresses on stack %08X %08X %08X\n", &_Dst, &_Src, &Size);
        //printf("CopyTexture stack on function entry : return %08X, _Dst = %08X, _Src = %08X, Size = %08X\n",(&local + 1), (&local + 2), * (&local + 3), * (&local + 4));
        //printf("CopyTexture stack on function entry : return %08X, _Dst = %08X, _Src = %08X, Size = %08X\n", *(DWORD*)(((DWORD)stack) + 4), *(stack), *(DWORD*)(((DWORD)stack) - 4), *(DWORD*)(((DWORD)stack) - 8));
        printf("CopyTexture stack on function entry : return %08X, _Dst = %08X, _Src = %08X, Size = %08X\n", *(stack - 2), *(stack), *(stack + 1), *(stack + 2));
        printf("CopyTexture : memcpy(%08X, %08X, %d)\n", _Dst, _Src, Size);
        if (_Dst == NULL || _Src == NULL) DebugBreak();
        auto ret = memcpy(_Dst, _Src, Size);

        //printf("CopyTexture stack on function return : return %08X, _Dst = %08X, _Src = %08X, Size = %08X\n", *(DWORD*)(((DWORD)stack) + 4), *(stack), *(DWORD*)(((DWORD)stack) - 4), *(DWORD*)(((DWORD)stack) - 8));
        //printf("CopyTexture stack on function return : return %08X, _Dst = %08X, _Src = %08X, Size = %08X\n", (&local + 1), (&local + 2), *(&local + 3), *(&local + 4));
        printf("CopyTexture stack on function return : return %08X, _Dst = %08X, _Src = %08X, Size = %08X\n", *(stack - 2), *(stack), *(stack + 1), *(stack + 2));
        return ret;
    }

    __declspec(naked) void CopyTexture_memcpy_wrapper() {
        __asm {
            pop ebp; //old return
            push esp; //stack pointer
            call CopyTexture_memcpy_wrapperCPP;
            pop edx;
            push ebp;
            ret;
        }
    }

    void __cdecl printDxtOob() {
        printf("Array out of bounds in EA::Jobs::Dxt::EncoderJob, preventing crash?\a\n");
    }

    __declspec(naked) void DxtEncoderJobArrayCheck() {
        __asm {
            mov eax, dword ptr[ESP + 0x68];
            cmp eax, 100;
            jae skip; //jae is signed jbe

            mov edx, 0x00aec740;
            call edx;

            push 0x009eecc4;
            ret;

        skip:
            //            mov al, 0x1;
            //            mov edx, 0x009eebf0;
            //            jmp edx;
            call printDxtOob;
            push 0x009eebf0;
            ret;
        }
    }










    static bool initialized = false;

    void doTests() {

        using namespace prints;
        //using namespace quotes;
        using namespace regionCops;
        using namespace imGuiStuff;
        using namespace brokenIdleCam;
        using namespace misc;
        using namespace DebugCarTestHelpers;

        AttribEditor::InitHashMaps();


		DebugCarTestHelpers::Inject();
        //rideHeightDrop::Inject(); //TODO will maybe work better through autosculpt screen ?

        //loading screen quotes randomizer (BROKEN)
        switch (CURRENT_GAME_VERSION) {
        case UC_1_0: //UC 1.0
            //utils::jump(0x0058d32d, QuotesDetour);
            //quotesDetourReturn = (void*)0x0058d35d;
            break;
        case UC_1_21: //UC 1.0.1.18
            //utils::jump(0x0057C00d, QuotesDetour);
            //quotesDetourReturn = (void*)0x0057c03d;
            break;
        default:
            break;
        }

        //other stuff
        switch (CURRENT_GAME_VERSION) {
        case UC_1_0: //UC 1.0
        {

            //fuck this game version it fucking sucks

            //utils::jump(0x005b5192, FECarsShopMenuDetour);
            //FECarsShopMenuDetourReturn = 0x005b52de;

            //FUN_addCarToRegion_00518220 = (void(__fastcall*)(DWORD this_, DWORD unaff, DWORD, SavegameCar*)) 0x0052e050;
            //FUN_00507030 = (bool(__fastcall*)(DWORD * this_)) 0x0051d340;
            //SavegameCar_update_00507610 = (void(__fastcall*)(SavegameCar * this_)) 0x0051d7c0;
        }
        break;

        case UC_1_21: //UC 1.0.1.18

        {
            //FUN_addCarToRegion_00518220 = (void(__fastcall*)(DWORD this_, DWORD unaff, DWORD, FECarRecord*)) 0x00518220;
            //FUN_00507030 = (bool(__fastcall*)(DWORD * this_)) 0x00507030;
            //SavegameCar_update_00507610 = (void(__fastcall*)(FECarRecord * this_)) 0x00507610;




            //utils::jump(0x0040ed78, copPresetTest);
            //copPresetTestReturn = (void*)0x0040ed7f;

            //utils::jump(0x006b7aaa, copPresetTest2); //crasj
            //copPresetTest2Return = (void*)0x006b7ab7;

            //utils::jump(0x0040ee10, copPresetTest3);
            //copPresetTest3Return = (void*)0x0040ee17;

            //utils::jump(0x0040e790, interceptPresetrideSpawn);
            //interceptPresetrideSpawnReturn = (void*)0x0040e797;

            // skips pre-loading presetrides
            //utils::nop(0x00513ab1, 5); //DO.NOT.EVER.FUCKING.UNCOMMENT.THIS
            //utils::nop(0x0054193d, 5); //NECESSARY FOR CREATING A NEW SAVE (albeit maybe unoptimized because it loads every single fucking preset not just the relevant ones)




                //if (utils::get<char>(0x006b6a44) != 0xc7) cout << "ExOpts detected\n";



                //utils::set(0x00826188, 0xFFFFFFFF); //changes rendering settings for carshadow

                //REPLACE UG2 FUNCTION VERSION - ONLY WORKS WITH THE SIGNATURE WITH JUST CARRENDERINFO (! - REVERSE ASSEMBLER BYTES IN 2- AND 4-BYTE UINTS)
                //utils::set<uint8_t>(0x008373b6, 0x57); //push edi
                //utils::call(0x008373b7, ReplaceCarShadow); //call
                //utils::set<uint16_t>(0x008373bc, 0xd8dd); //fstp st(0)
                //utils::set<uint8_t>(0x008373be, 0xE9); //jmp
                //utils::set<uint32_t>(0x008373bf, 0x000000D5); //jmp 00837498



                //utils::jump(0x0060c5ab, harvestGCareerHub);


                //utils::set<UINT>(0x007fed33, 0x19860); //vanilla size for Track Streaming Pool
                //utils::set<UINT>(0x007fed33, 0x100000); 





            //restore prints
            {
                //is it ok or does it need to be disabled again
                utils::jump(0x0090c209, restoreDisabledPrint0); //might also cause random crashes (or not ?)
                restoreDisabledPrintFixupReturn = (void*)0x0090c213;
                utils::call(0x009048cb, restoreDisabledPrintFixup);

                //utils::jump(0x006d9570, restoreDsbPrint_006d9570); //works SOMETIMES but hacky and crashy
                //utils::setFun(0x009e899c, aptDebugPrint); //replaces the apt debug print function

                //utils::set<char>(0x8104d1, 0x24); //apt sets Debug = 1
                //utils::set<char>(0x8104e5, 0x24); //apt sets CafeTrace = 1


                //lua ?
                utils::jump(0x00490591, somethingPrintName);

//                utils::set(0x00bc3338, Fesl_Debug_replacement);

                CarSkinManager__NextTask = utils::call(0x008504b9, CarSkinManager__NextTask_wrapper);
            }

            //replace prints
            {
                utils::call(0x0085865a, replacePrint_006d9570); //CarRenderInfo or smth
                utils::call(0x00858693, replacePrint_006d9570);
                utils::call(0x008587c8, replacePrint_006d9570);
                utils::call(0x008587fa, replacePrint_006d9570);

                utils::call(0x0040f790, replacePrint_006d9570); //GPS
                utils::call(0x00429966, replacePrint_006d9570); //SurveyManager
                utils::call(0x00438acc, replacePrint_006d9570); //AICopManager
                utils::call(0x0043cb85, replacePrint_006d9570); //AIThink
                utils::call(0x00441bc3, replacePrint_006d9570);
                utils::call(0x00441f41, replacePrint_006d9570);
                utils::call(0x00445d58, replacePrint_006d9570);
                utils::call(0x00445d66, replacePrint_006d9570);
                utils::call(0x00445d74, replacePrint_006d9570);
                utils::call(0x00449990, replacePrint_006d9570);
                utils::call(0x0044cf30, replacePrint_006d9570);
                utils::call(0x00450982, replacePrint_006d9570);
                utils::call(0x45b5d2, replacePrint_006d9570);
                utils::call(0x00523328, replacePrint_006d9570);//decompress
                utils::call(0x52a4d9, replacePrint_006d9570);
                utils::call(0x52a7f9, replacePrint_006d9570);
                utils::call(0x52c510, replacePrint_006d9570);
                utils::call(0x00540C88, printfSimpleCdecl);//memcard stuff
                utils::call(0x540CBC, printfSimpleCdecl);
                utils::call(0x540CF2, printfSimpleCdecl);
                utils::call(0x541956, printfSimpleCdecl);
                utils::call(0x5519B8, printfSimpleCdecl);
                utils::call(0x551A50, printfSimpleCdecl);
                utils::call(0x551A78, printfSimpleCdecl);
                utils::call(0x551AC7, printfSimpleCdecl);
                utils::call(0x551b2d, printfSimpleCdecl);
                utils::call(0x551BB8, printfSimpleCdecl);
                utils::call(0x551BF8, printfSimpleCdecl);
                utils::call(0x551C35, printfSimpleCdecl);
                utils::call(0x551C45, printfSimpleCdecl);
                utils::call(0x551C65, printfSimpleCdecl);
                utils::call(0x551CA5, printfSimpleCdecl);
                utils::call(0x551CF0, printfSimpleCdecl);
                utils::call(0x551D7A, printfSimpleCdecl);
                utils::call(0x551DCE, printfSimpleCdecl);
                utils::call(0x551E0E, printfSimpleCdecl);
                utils::call(0x551E6E, printfSimpleCdecl);
                utils::call(0x551E9D, printfSimpleCdecl);
                utils::call(0x551ED0, printfSimpleCdecl);
                utils::call(0x551F06, printfSimpleCdecl);
                utils::call(0x551F3F, printfSimpleCdecl);
                utils::call(0x551F70, printfSimpleCdecl);
                utils::call(0x551FA0, printfSimpleCdecl);
                utils::call(0x55F1E7, printfSimpleCdecl);
                utils::call(0x55F25B, printfSimpleCdecl);
                utils::call(0x55F2E8, printfSimpleCdecl);
                utils::call(0x55F6B9, printfSimpleCdecl);
                utils::call(0x55F6E5, printfSimpleCdecl);
                utils::call(0x55F8D4, printfSimpleCdecl);
                utils::call(0x5BA123, replacePrint_006d9570);
                ////maybe something around 5DC968
                utils::call(0x6012B4, replacePrint_006d9570);
                utils::call(0x6021CE, replacePrint_006d9570);
                utils::call(0x60CC0E, replacePrint_006d9570);
                utils::call(0x60CCC0, replacePrint_006d9570);

                utils::call(0x689616, replacePrint_006d9570);
                utils::call(0x689FF5, replacePrint_006d9570);
                utils::call(0x68B8AE, replacePrint_006d9570);
                utils::call(0x68E958, replacePrint_006d9570);
                utils::call(0x68FEE6, replacePrint_006d9570);
                utils::call(0x68FF02, replacePrint_006d9570);
                utils::call(0x691C1D, replacePrint_006d9570);

                utils::call(0x6CB115, replacePrint_006d9570);
                utils::call(0x6cbd39, replacePrint_006d9570);
                utils::call(0x6cbd7c, replacePrint_006d9570);
                utils::call(0x6cbdc0, replacePrint_006d9570);
                utils::call(0x6cc065, replacePrint_006d9570);
                utils::call(0x6cc4cc, replacePrint_006d9570);
                utils::call(0x6cc4f4, replacePrint_006d9570);
                utils::call(0x6cd98a, replacePrint_006d9570);
                utils::call(0x6cd9b1, replacePrint_006d9570);
                utils::call(0x6cdb18, replacePrint_006d9570);
                utils::call(0x6cddcf, replacePrint_006d9570);
                utils::call(0x6d016b, replacePrint_006d9570);
                utils::call(0x6d01ba, replacePrint_006d9570);
                utils::call(0x6d01e7, replacePrint_006d9570);
                utils::call(0x6d03b0, replacePrint_006d9570);
                utils::call(0x6d049b, replacePrint_006d9570);
                utils::call(0x6d04c1, replacePrint_006d9570);
                utils::call(0x6d04f7, replacePrint_006d9570);
                utils::call(0x6d05ba, replacePrint_006d9570);
                utils::call(0x6d0619, replacePrint_006d9570);

                //new
                utils::call(0x6d076e, replacePrint_006d9570);
                //utils::call(0x6d9570, replacePrint_006d9570);
                utils::call(0x6d0aa9, replacePrint_006d9570);
                utils::call(0x6d0ba4, replacePrint_006d9570);
                utils::call(0x6d0cf5, replacePrint_006d9570);
                utils::call(0x6d0e39, replacePrint_006d9570);
                utils::call(0x6d0ec2, replacePrint_006d9570);
                utils::call(0x6d1103, replacePrint_006d9570);
                utils::call(0x6d1161, replacePrint_006d9570);
                utils::call(0x6d118a, replacePrint_006d9570);
                utils::call(0x6d124a, replacePrint_006d9570);
                utils::call(0x6d12a9, replacePrint_006d9570);
                utils::call(0x6d144f, replacePrint_006d9570);
                utils::call(0x6d1551, replacePrint_006d9570);
                utils::call(0x6d166b, replacePrint_006d9570);
                utils::call(0x6d1752, replacePrint_006d9570);
                utils::call(0x6d1881, replacePrint_006d9570);
                utils::call(0x6d3f91, replacePrint_006d9570);
                utils::call(0x6d40b8, replacePrint_006d9570);
                utils::call(0x6d4170, replacePrint_006d9570);
                utils::call(0x6d41ca, replacePrint_006d9570);
                utils::call(0x6d430a, replacePrint_006d9570);
                utils::call(0x6d438a, replacePrint_006d9570);
                utils::call(0x6d43d5, replacePrint_006d9570);
                utils::call(0x6d7216, replacePrint_006d9570);
                ////maybe at 6db126
                //utils::call(0x6dbabd, replacePrint_006d9570);

                utils::call(0x708d42, replacePrint_006d9570);
                utils::call(0x70bedb, replacePrint_006d9570);
                utils::call(0x7141ad, replacePrint_006d9570);
                utils::call(0x84bc2a, replacePrint_006d9570); //CarRenderInfo::CarRenderInfo
                utils::call(0x854724, replacePrint_006d9570); //RideInfo::SetStockParts()
                utils::call(0x869825, replacePrint_006d9570);
                utils::call(0x873bb4, replacePrint_006d9570);
                //utils::setFun(0x01888504, replacePrint_006d9570); //rw::core::filesystem printer
                utils::call(0x981a39, printfSimpleCdecl);//not sure if these are 1st or 2nd print type
                utils::call(0x981ab0, replacePrint_006d9570);
                utils::call(0x981b10, replacePrint_006d9570);
                utils::call(0x981b56, replacePrint_006d9570);
                utils::call(0x981bc5, replacePrint_006d9570);
                utils::call(0x981c2a, replacePrint_006d9570);
                utils::call(0x981c9e, replacePrint_006d9570);
                utils::call(0x981fcc, replacePrint_006d9570);
                utils::call(0x982018, replacePrint_006d9570);
                utils::call(0x9820e6, replacePrint_006d9570);
                utils::call(0x982153, replacePrint_006d9570);
                utils::call(0x982199, replacePrint_006d9570);
                utils::call(0x9821fa, replacePrint_006d9570);
                utils::call(0x982268, replacePrint_006d9570);
                utils::call(0x98232a, replacePrint_006d9570);
                utils::call(0x982361, replacePrint_006d9570);
                utils::call(0x9823cc, replacePrint_006d9570);//end of not sure
                utils::call(0xb1adc9, replacePrint_006d9570);//unwind
                utils::call(0xb1b2a1, replacePrint_006d9570);
                utils::call(0xb1b2b3, replacePrint_006d9570);
                utils::call(0xb1b2c5, replacePrint_006d9570);
                utils::call(0xb1b331, replacePrint_006d9570);
                utils::call(0xb1b343, replacePrint_006d9570);
                utils::call(0xb21a39, replacePrint_006d9570);
                utils::call(0xb21ca9, replacePrint_006d9570);
                utils::call(0xb21f09, replacePrint_006d9570);
                utils::call(0xb21f39, replacePrint_006d9570);
                utils::call(0xb21fb9, replacePrint_006d9570);
                utils::call(0xb22019, replacePrint_006d9570);
                utils::call(0xb2207b, replacePrint_006d9570);
                utils::call(0xb2208d, replacePrint_006d9570);
                utils::call(0xb22339, replacePrint_006d9570);
                utils::call(0xb22369, replacePrint_006d9570);
                utils::call(0xb223f9, replacePrint_006d9570);
                utils::call(0xb24749, replacePrint_006d9570);
                utils::call(0xb2533C, replacePrint_006d9570);
                utils::call(0xB25351, replacePrint_006d9570);
                //a billion more AptMapItem
                utils::call(0xb26e69, replacePrint_006d9570);
                utils::call(0xb27C2A, replacePrint_006d9570);
                utils::call(0xB27C3F, replacePrint_006d9570);
                //...
                utils::call(0xb2fcc1, replacePrint_006d9570);
                //billion more unwinds... 

                utils::call(0x84bc2a, replacePrint_006d9570);
            }



            ////utils::nop(0x0057d0db, 6); //remove vinyl color restriction, useless
            //utils::nop(0x0057cdd7, 6); //remove vinyl fullbody restriction
            //utils::nop(0x0057d06e, 2); //remove vinyl mirror restriction

            //add items to the vinyl edit menu - entire function replacement
            //utils::call(0x00588519, SetupVinylTransformMenu);





            //racer count fuckeries
            //utils::set<char>(0x62AD02, 0x6C); //increase function stack size
            //utils::set<char>(0x62AE1F, 0x6C); //increase function stack size
            //other shit dont work


            /*
                    008547e7 5f              POP        EDI
                    008547e8 67 5e           POP        ESI
                    008547ea 5d              POP        EBP
                    008547eb b8 00 00        MOV        EAX, 0x0
                             00 00
                    008547f0 c2 08 00        RET        0x8
                                         ********** FUN_008547c0 Exit **********


            */


            //utils::set(0x0068fba2, MemPool_World_Size);
            //utils::set(0x005dd0c6, MemPool_World_Size);

            //utils::set(0x007fed33, MemPool_TS_Size);






            //            utils::jump(0x0052a585, TexList_detour);
            ////            cout << "textures list at " << &texturesList << "\n";
            //            utils::call(0x8442B2, loadCarTexturesReplacement);
            //            utils::call(0x858744, loadCarTexturesReplacement);
            //            utils::call(0x84827e, loadCarTexturesReplacement);
            //            utils::call(0x8460bb, loadCarTexturesReplacement);

                        //utils::jump(0x008461f3, disableTexListingDetour);
                        //utils::jump(0x0083d3d9, enableTexListingDetour);




                        //force per-part rendering in game world
            //            utils::nop(0x0084b2b2, 2); //maybe not needed

            //            utils::nop(0x0084bba1, 2); // force compiled rendering in FE
            //            utils::nop(0x0084bbac, 6); // force per part rendering in world (damage needs to be 






            //*(DWORD*)(0x00cbb290) = -1; //PhotoMode menu, normally 0x52
            //*(DWORD*)(0x00cbb038) = 0x52; //DebugCarTest, normally 0x26

            //utils::call(0x00551399, FeScreenManagerGetScreen_spoof);
            //utils::call(0x005513e8, FeScreenManagerGetScreen_spoof);
            //utils::call(0x00551435, FeScreenManagerGetScreen_spoof);
            //utils::call(0x00551500, FeScreenManagerGetScreen_spoof);
            //utils::call(0x0057931b, FeScreenManagerGetScreen_spoof);

            //utils::jump(0x00551390, SetDebugCarName2);
            //utils::jump(0x005513e0, SetDebugCarName1);

            ////*(DWORD*)0x00cbb294 = 0x00b72dd8; //push DebugCarTest string instead of PhotoMode one (PhotoMode is 0x00b72af8)
            ////*(DWORD*)0x00cbb298 = 0x0055ec90; //push DebugCarTest init function instead of PhotoMode one (PhotoMode is 0x0055fe20)

            ////*(DWORD*)0x00cbb324 = 0x00b72dd8; //CodeEntry
            ////*(DWORD*)0x00cbb328 = 0x0055ec90;



            //idle cam
            //CDActionDrive__Update_004d7490 = utils::set(0x00b6f790, CDActionDrive__Update_wrapper);


            //utils::nop(0x00855a3a, 5); //allow to have more than 3 removed parts from a presetride -> NO! likely memory stomp


            //fe position troles, only moves the car, quite silly
            //utils::set(0x005d7365, "PB_Monorail");
            //utils::set(0x005d7389, "PB_Monorail");
            //utils::set(0x005d739d, "PB_Monorail");
            //utils::set(0x005d73a9, "PB_Monorail");



            //troll paint slots
            utils::set(0x005990f2, allSlots);
            utils::set(0x005990fc, IM_COUNTOF(allSlots));

            utils::set(0x005990dc, allSlots);
            utils::set(0x005990e6, IM_COUNTOF(allSlots));

            utils::set(0x0059910e, allSlots);
            utils::set(0x00599118, IM_COUNTOF(allSlots));

            utils::set(0x0059912e, allSlots);
            utils::set(0x00599124, IM_COUNTOF(allSlots));


            //using namespace VinylsSelectMenu;




            // vinyls rasterizer crashes
            FUN_009ef390 = utils::call(0x009f0a44, FUN_009ef390_wrapper); //try to fix the random crash in vinyls rasterizer
            utils::call(0x009f0a9c, FUN_009ef390_wrapper);

            utils::call(0x00818afa, CopyTexture_memcpy_wrapper);
            utils::call(0x00818b34, CopyTexture_memcpy_wrapper);

            utils::jump(0x009eecbf, DxtEncoderJobArrayCheck);








            






            //i cba this is way too hardcoded and annoying
            //utils::set(0x00b7cedc, FEPerformanceStateManager__HandleOptionSelected);
            //utils::call(0x00598a4b, FEPerformanceStateManager__GetRoot);
            //utils::call(0x00598a85, FEPerformanceStateManager__GetRoot);






            utils::nop(0x00a07469, 2); //force allocator auto validate
            utils::nop(0x00a07176, 2);


            //utils::call(0x005bd0e3, DetermineHudFeatures_spoof);

        }
        break;
        default:
            break;
        }

        initialized = true;
        std::cout << "UCE testing section enabled - built " << __DATE__ << " " << __TIME__ << "\n";
    }

}
#endif