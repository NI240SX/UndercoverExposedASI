#pragma once
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "nfs_structs.h"
#include "MiscGameFuncs.h"
#include "AttribEditor.h"



namespace CarStableEditor {
    void EnumFlags(int data, const char* items_separated_by_zeroes) {
        float width = ImGui::CalcItemWidth();
        ImGui::SetNextItemWidth(2 * width / 3);
        bool showFlags = ImGui::TreeNodeEx("Flags", ImGuiTreeNodeFlags_NoTreePushOnOpen);

        ImGui::SameLine();
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (ImGui::InputInt("##enumManual", (int*)data)) {}

        if (showFlags) {
            ImGui::TreePush("Flags");
            int items_count = 0;
            const char* p = items_separated_by_zeroes;
            int idx = 0;

            {
                bool cur = (*(int*)data) & 1 << idx;
                if (*p != ' ' && ImGui::Checkbox(p, &cur)) {
                    if (cur) {
                        (*(int*)data) |= 1 << idx;
                    }
                    else {
                        (*(int*)data) &= ~(1 << idx);
                    }
                }
                p += ImStrlen(p) + 1;

            }

            while (*p) {
                bool cur = (*(int*)data) & 1 << idx;
                if (*p != ' ' && ImGui::Checkbox(p, &cur)) {
                    if (cur) {
                        (*(int*)data) |= 1 << idx;
                    }
                    else {
                        (*(int*)data) &= ~(1 << idx);
                    }
                }
                p += ImStrlen(p) + 1;
                idx++;
            }

            ImGui::TreePop();
        }
    }

    const char* CarPartIDToString(int cpid) {
        switch (cpid) {
        case BADGING_BUMPER_SET_FRONT:
            return "BADGING_BUMPER_SET_FRONT";
        case BADGING_BUMPER_SET_REAR:
            return "BADGING_BUMPER_SET_REAR";
        case BADGING_FENDER_FRONT_LEFT:
            return "BADGING_FENDER_FRONT_LEFT";
        case BADGING_FENDER_FRONT_RIGHT:
            return "BADGING_FENDER_FRONT_RIGHT";
        case BADGING_FENDER_REAR_LEFT:
            return "BADGING_FENDER_REAR_LEFT";
        case BADGING_FENDER_REAR_RIGHT:
            return "BADGING_FENDER_REAR_RIGHT";
        case BADGING_TRUNK:
            return "BADGING_TRUNK";
        case BASE:
            return "BASE";
        case BODY:
            return "BODY";
        case BODY_DOORLINE:
            return "BODY_DOORLINE";
        case BRAKE_CALIPER_FRONT:
            return "BRAKE_CALIPER_FRONT";
        case BRAKE_CALIPER_REAR:
            return "BRAKE_CALIPER_REAR";
        case BRAKE_ROTOR_FRONT:
            return "BRAKE_ROTOR_FRONT";
        case BRAKE_ROTOR_REAR:
            return "BRAKE_ROTOR_REAR";
        case BRAKELIGHT_GLASS_LEFT:
            return "BRAKELIGHT_GLASS_LEFT";
        case BRAKELIGHT_GLASS_RIGHT:
            return "BRAKELIGHT_GLASS_RIGHT";
        case BRAKELIGHT_LEFT:
            return "BRAKELIGHT_LEFT";
        case BRAKELIGHT_RIGHT:
            return "BRAKELIGHT_RIGHT";
        case BUMPER_FRONT:
            return "BUMPER_FRONT";
        case BUMPER_FRONT_EXTRA:
            return "BUMPER_FRONT_EXTRA";
        case BUMPER_REAR:
            return "BUMPER_REAR";
        case BUMPER_REAR_EXTRA:
            return "BUMPER_REAR_EXTRA";
        case CHASSIS:
            return "CHASSIS";
        case DAMAGE_BODY:
            return "DAMAGE_BODY";
        case DAMAGE_BRAKELIGHT_LEFT:
            return "DAMAGE_BRAKELIGHT_LEFT";
        case DAMAGE_BRAKELIGHT_RIGHT:
            return "DAMAGE_BRAKELIGHT_RIGHT";
        case DAMAGE_BUMPER_FRONT:
            return "DAMAGE_BUMPER_FRONT";
        case DAMAGE_BUMPER_REAR:
            return "DAMAGE_BUMPER_REAR";
        case DAMAGE_DOOR_LEFT:
            return "DAMAGE_DOOR_LEFT";
        case DAMAGE_DOOR_REAR_LEFT:
            return "DAMAGE_DOOR_REAR_LEFT";
        case DAMAGE_DOOR_REAR_RIGHT:
            return "DAMAGE_DOOR_REAR_RIGHT";
        case DAMAGE_DOOR_RIGHT:
            return "DAMAGE_DOOR_RIGHT";
        case DAMAGE_FENDER_FRONT_LEFT:
            return "DAMAGE_FENDER_FRONT_LEFT";
        case DAMAGE_FENDER_FRONT_RIGHT:
            return "DAMAGE_FENDER_FRONT_RIGHT";
        case DAMAGE_HEADLIGHT_LEFT:
            return "DAMAGE_HEADLIGHT_LEFT";
        case DAMAGE_HEADLIGHT_RIGHT:
            return "DAMAGE_HEADLIGHT_RIGHT";
        case DAMAGE_HOOD:
            return "DAMAGE_HOOD";
        case DAMAGE_SIDEMIRROR_LEFT:
            return "DAMAGE_SIDEMIRROR_LEFT";
        case DAMAGE_SIDEMIRROR_RIGHT:
            return "DAMAGE_SIDEMIRROR_RIGHT";
        case DAMAGE_TRUNK:
            return "DAMAGE_TRUNK";
        case DAMAGE_TRUNK911:
            return "DAMAGE_TRUNK911";
        case DAMAGE_WIDEBODY:
            return "DAMAGE_WIDEBODY";
        case DAMAGE_WIDEBODY_BUMPER_FRONT:
            return "DAMAGE_WIDEBODY_BUMPER_FRONT";
        case DAMAGE_WIDEBODY_BUMPER_REAR:
            return "DAMAGE_WIDEBODY_BUMPER_REAR";
        case DAMAGE_WIDEBODY_DOOR_LEFT:
            return "DAMAGE_WIDEBODY_DOOR_LEFT";
        case DAMAGE_WIDEBODY_DOOR_REAR_LEFT:
            return "DAMAGE_WIDEBODY_DOOR_REAR_LEFT";
        case DAMAGE_WIDEBODY_DOOR_REAR_RIGHT:
            return "DAMAGE_WIDEBODY_DOOR_REAR_RIGHT";
        case DAMAGE_WIDEBODY_DOOR_RIGHT:
            return "DAMAGE_WIDEBODY_DOOR_RIGHT";
        case DAMAGE_WIDEBODY_FENDER_FRONT_LEFT:
            return "DAMAGE_WIDEBODY_FENDER_FRONT_LEFT";
        case DAMAGE_WIDEBODY_FENDER_FRONT_RIGHT:
            return "DAMAGE_WIDEBODY_FENDER_FRONT_RIGHT";
        case DAMAGE_WINDOW_FRONT:
            return "DAMAGE_WINDOW_FRONT";
        case DAMAGE_WINDOW_FRONT_LEFT:
            return "DAMAGE_WINDOW_FRONT_LEFT";
        case DAMAGE_WINDOW_FRONT_RIGHT:
            return "DAMAGE_WINDOW_FRONT_RIGHT";
        case DAMAGE_WINDOW_REAR:
            return "DAMAGE_WINDOW_REAR";
        case DAMAGE_WINDOW_REAR_LEFT:
            return "DAMAGE_WINDOW_REAR_LEFT";
        case DAMAGE_WINDOW_REAR_RIGHT:
            return "DAMAGE_WINDOW_REAR_RIGHT";
        case DECAL_FRONT_WINDOW:
            return "DECAL_FRONT_WINDOW";
        case DECAL_REAR_WINDOW:
            return "DECAL_REAR_WINDOW";
        case DOOR_LEFT:
            return "DOOR_LEFT";
        case DOOR_REAR_LEFT:
            return "DOOR_REAR_LEFT";
        case DOOR_REAR_RIGHT:
            return "DOOR_REAR_RIGHT";
        case DOOR_RIGHT:
            return "DOOR_RIGHT";
        case DOORHANDLE_FRONT_LEFT:
            return "DOORHANDLE_FRONT_LEFT";
        case DOORHANDLE_FRONT_RIGHT:
            return "DOORHANDLE_FRONT_RIGHT";
        case DOORHANDLE_REAR_LEFT:
            return "DOORHANDLE_REAR_LEFT";
        case DOORHANDLE_REAR_RIGHT:
            return "DOORHANDLE_REAR_RIGHT";
        case DRIVER:
            return "DRIVER";
        case ENGINE:
            return "ENGINE";
        case EXHAUST:
            return "EXHAUST";
        case EXHAUST_TIPS_CENTER:
            return "EXHAUST_TIPS_CENTER";
        case EXHAUST_TIPS_LEFT:
            return "EXHAUST_TIPS_LEFT";
        case EXHAUST_TIPS_RIGHT:
            return "EXHAUST_TIPS_RIGHT";
        case FENDER_FRONT_LEFT:
            return "FENDER_FRONT_LEFT";
        case FENDER_FRONT_RIGHT:
            return "FENDER_FRONT_RIGHT";
        case HEADLIGHT_GLASS_LEFT:
            return "HEADLIGHT_GLASS_LEFT";
        case HEADLIGHT_GLASS_RIGHT:
            return "HEADLIGHT_GLASS_RIGHT";
        case HEADLIGHT_LEFT:
            return "HEADLIGHT_LEFT";
        case HEADLIGHT_RIGHT:
            return "HEADLIGHT_RIGHT";
        case HOOD:
            return "HOOD";
        case LICENSE_PLATE:
            return "LICENSE_PLATE";
        case LIGHTBAR:
            return "LIGHTBAR";
        case ROLL_CAGE:
            return "ROLL_CAGE";
        case ROOF:
            return "ROOF";
        case ROOF_INSIDE:
            return "ROOF_INSIDE";
        case ROOFSCOOP:
            return "ROOFSCOOP";
        case SEAT_LEFT:
            return "SEAT_LEFT";
        case SEAT_RIGHT:
            return "SEAT_RIGHT";
        case SIDEMIRROR_LEFT:
            return "SIDEMIRROR_LEFT";
        case SIDEMIRROR_RIGHT:
            return "SIDEMIRROR_RIGHT";
        case SKIRT_LEFT:
            return "SKIRT_LEFT";
        case SKIRT_RIGHT:
            return "SKIRT_RIGHT";
        case SPOILER:
            return "SPOILER";
        case STEERINGWHEEL:
            return "STEERINGWHEEL";
        case TRUNK:
            return "TRUNK";
        case UNIVERSAL_SPOILER_BASE:
            return "UNIVERSAL_SPOILER_BASE";
        case WHEEL_FRONT:
            return "WHEEL_FRONT";
        case WHEEL_REAR:
            return "WHEEL_REAR";
        case WINDOW_FRONT:
            return "WINDOW_FRONT";
        case WINDOW_FRONT_LEFT:
            return "WINDOW_FRONT_LEFT";
        case WINDOW_FRONT_RIGHT:
            return "WINDOW_FRONT_RIGHT";
        case WINDOW_REAR:
            return "WINDOW_REAR";
        case WINDOW_REAR_LEFT:
            return "WINDOW_REAR_LEFT";
        case WINDOW_REAR_RIGHT:
            return "WINDOW_REAR_RIGHT";
        case BRAKE_PACKAGE:
            return "BRAKE_PACKAGE";
        case DRIVETRAIN_PACKAGE:
            return "DRIVETRAIN_PACKAGE";
        case ENGINE_PACKAGE:
            return "ENGINE_PACKAGE";
        case FORCED_INDUCTION_PACKAGE:
            return "FORCED_INDUCTION_PACKAGE";
        case INTERIOR:
            return "INTERIOR";
        case LIVERY:
            return "LIVERY";
        case NITROUS_PACKAGE:
            return "NITROUS_PACKAGE";
        case SUSPENSION_PACKAGE:
            return "SUSPENSION_PACKAGE";
        case TIRE_FRONT:
            return "TIRE_FRONT";
        case TIRE_PACKAGE:
            return "TIRE_PACKAGE";
        case TIRE_REAR:
            return "TIRE_REAR";
        case VECTORVINYL:
            return "VECTORVINYL";
        default:
            return "INVALID";
        }
    }

    const char* ePaintSlotToString(int cpid) {
        switch (cpid) {
        case CUSTOM_PAINT_SLOT_BODY:
            return "CUSTOM_PAINT_SLOT_BODY";
        case CUSTOM_PAINT_SLOT_RIMS_FRONT:
            return "CUSTOM_PAINT_SLOT_RIMS_FRONT";
        case CUSTOM_PAINT_SLOT_RIMS_REAR:
            return "CUSTOM_PAINT_SLOT_RIMS_REAR";
        case CUSTOM_PAINT_SLOT_ROLLCAGE:
            return "CUSTOM_PAINT_SLOT_ROLLCAGE";
        case CUSTOM_PAINT_SLOT_BUMPER_FRONT:
            return "CUSTOM_PAINT_SLOT_BUMPER_FRONT";
        case CUSTOM_PAINT_SLOT_BUMPER_REAR:
            return "CUSTOM_PAINT_SLOT_BUMPER_REAR";
        case CUSTOM_PAINT_SLOT_SIDESKIRT:
            return "CUSTOM_PAINT_SLOT_SIDESKIRT";
        case CUSTOM_PAINT_SLOT_HOOD:
            return "CUSTOM_PAINT_SLOT_HOOD";
        case CUSTOM_PAINT_SLOT_MIRROR:
            return "CUSTOM_PAINT_SLOT_MIRROR";
        case CUSTOM_PAINT_SLOT_SPOILER:
            return "CUSTOM_PAINT_SLOT_SPOILER";
        case CUSTOM_PAINT_SLOT_WINDOW_TINT:
            return "CUSTOM_PAINT_SLOT_WINDOW_TINT";
        case CUSTOM_PAINT_SLOT_ROOFSCOOP:
            return "CUSTOM_PAINT_SLOT_ROOFSCOOP";
        default:
            return "INVALID";
        }
    }

    const char* AutosculptRegionIDToString(int cpid) {
        switch (cpid) {
        case RegionFrontBumper:
            return "RegionFrontBumper";
        case RegionRearBumper:
            return "RegionRearBumper";
        case RegionSkirtLeft:
            return "RegionSkirtLeft";
        case RegionSkirtRight:
            return "RegionSkirtRight";
        case RegionRimsFront:
            return "RegionRimsFront";
        case RegionRimsRear:
            return "RegionRimsRear";
        case RegionDoorLeft:
            return "RegionDoorLeft";
        case RegionDoorRight:
            return "RegionDoorRight";
        case RegionDoorRearLeft:
            return "RegionDoorRearLeft";
        case RegionDoorRearRight:
            return "RegionDoorRearRight";
        case RegionFenderFrontLeft:
            return "RegionFenderFrontLeft";
        case RegionFenderFrontRight:
            return "RegionFenderFrontRight";
        case RegionBody:
            return "RegionBody";
        case RegionHoods:
            return "RegionHoods";
        case RegionSpoilers:
            return "RegionSpoilers";
        case RegionRoofScoops:
            return "RegionRoofScoops";
        case RegionRoofHeight:
            return "RegionRoofHeight";
        case RegionExhaust:
            return "RegionExhaust";
        case RegionFrontWindow:
            return "RegionFrontWindow";
        case RegionRearWindow:
            return "RegionRearWindow";
        case RegionFrontLeftWindow:
            return "RegionFrontLeftWindow";
        case RegionFrontRightWindow:
            return "RegionFrontRightWindow";
        case RegionRearLeftWindow:
            return "RegionRearLeftWindow";
        case RegionRearRightWindow:
            return "RegionRearRightWindow";
        case RegionLeftDoor:
            return "RegionLeftDoor";
        case RegionRightDoor:
            return "RegionRightDoor";
        case RegionInterior:
            return "RegionInterior";
        case RegionDoorline:
            return "RegionDoorline";
            //case RegionWindTunnelType1:
            //    return "RegionWindTunnelType1";
            //case RegionWindTunnelType2:
            //    return "RegionWindTunnelType2";
            //case RegionWindTunnelType3:
            //    return "RegionWindTunnelType3";
            //case RegionWindTunnelType4:
            //    return "RegionWindTunnelType4";
            //case RegionWindTunnelType5:
            //    return "RegionWindTunnelType5";
            //case RegionWindTunnelType6:
            //    return "RegionWindTunnelType6";
            //case RegionWindTunnelType7:
            //    return "RegionWindTunnelType7";
            //case RegionWindTunnelType8:
            //    return "RegionWindTunnelType8";
            //case RegionWindTunnelType9:
            //    return "RegionWindTunnelType9";
            //case RegionWindTunnelType10:
            //    return "RegionWindTunnelType10";
        case RegionRearBumperExtra:
            return "RegionRearBumperExtra";
        case RegionFrontBumperExtra:
            return "RegionFrontBumperExtra";
        default:
            return "RegionInvalid";
        }
    }

    constexpr auto frontend = 0x85885722;
    constexpr auto pvehicle = 0x4A97EC8F;
    constexpr auto presetride = 0x27E73952;
    constexpr auto car = 0xA13753EB;

    static FECarRecord* curCar = NULL;
    static FECustomizationRecord* curCust = NULL;
    static FECareerRecord* curCareer = NULL;
    static FECarPartRecord* curPart = NULL;

    void EditCar(FEPlayerCarDB* stable);
    void UnpackCarRecord(FILE* in, FEPlayerCarDB* stable);
    void PackCarRecord(FILE* out, FEPlayerCarDB* stable);
    void EditCust(FEPlayerCarDB* stable);
    void EditCareer();
    void EditPart();

    void UnpackCarRecord(FILE* in, FEPlayerCarDB* stable) {

        fread(curCar, sizeof(FECarRecord), 1, in);
        if (curCar->PresetKey == 0) {
            curCar->Handle = curCar - stable->CarTable; //reset handle, TODO ok ?
        }
        if (0 <= curCar->Customization && curCar->Customization < 70) {
            //search for empty customization record
            for (int i = 0; i < 70; i++) {
                if (stable->Customizations[i].Handle == -1) {
                    fread(&stable->Customizations[i], sizeof(FECustomizationRecord), 1, in);
                    curCar->Customization = i;
                    stable->Customizations[i].Handle = i;
                    if (stable->Customizations[i].FirstCarPartRecordIndex != -1) {
                        short next = stable->Customizations[i].FirstCarPartRecordIndex;
                        while (next != -1) {
                            FECarPartRecord* part;
                            FECarPartRecord* previous = NULL;
                            //search for empty car part record
                            for (int j = 0; j < 9500; j++) {
                                if (stable->CarParts.mPool[j].mValue == -1) {
                                    part = &stable->CarParts.mPool[j];
                                    fread(part, sizeof(FECarPartRecord), 1, in);
                                    next = part->mNextElement;
                                    part->mNextElement = -1;

                                    if (previous == NULL) stable->Customizations[i].FirstCarPartRecordIndex = j;
                                    else previous->mNextElement = j;
                                    previous = part;
                                    goto partok;
                                }
                            }

                            //no more empty car part records
                            curCar->Handle = -1;
                            ImGui::OpenPopup("error_part");
                            ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
                            goto end;

                        partok:
                            ;
                        }
                    }
                    goto custok;
                }
            }

            //no more empty customization records
            curCar->Handle = -1;
            ImGui::OpenPopup("error_cust");
            ImVec2 center = ImGui::GetMainViewport()->GetCenter();
            ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
            goto end;

        }
    custok:
        if (0 <= curCar->CareerHandle && curCar->CareerHandle < 70) {
            //search for empty career record
            for (int i = 0; i < 70; i++) {
                if (stable->CareerRecords[i].Handle == -1) {
                    fread(&stable->CareerRecords[i], sizeof(FECareerRecord), 1, in);
                    curCar->CareerHandle = i;
                    stable->CareerRecords[i].Handle = i;
                    goto end;
                }
            }
        }

        //no more empty career records
        curCar->Handle = -1;
        ImGui::OpenPopup("error_career");
        ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    end:
        ;
    }

    void PackCarRecord(FILE* out, FEPlayerCarDB* stable) {
        fwrite(curCar, sizeof(FECarRecord), 1, out);
        if (0 <= curCar->Customization && curCar->Customization < 70) {
            fwrite(&stable->Customizations[curCar->Customization], sizeof(FECustomizationRecord), 1, out);
            if (stable->Customizations[curCar->Customization].FirstCarPartRecordIndex != -1) {
                short next = stable->Customizations[curCar->Customization].FirstCarPartRecordIndex;
                while (next != -1) {
                    auto part = &stable->CarParts.mPool[next];
                    fwrite(part, sizeof(FECarPartRecord), 1, out);
                    next = part->mNextElement;
                }
            }
        }
        if (0 <= curCar->CareerHandle && curCar->CareerHandle < 70) {
            fwrite(&stable->CareerRecords[curCar->CareerHandle], sizeof(FECareerRecord), 1, out);
        }
    }

    void ListCars(FEPlayerCarDB* stable) {
        if (ImGui::BeginChild("##trees", ImVec2(300, 0), ImGuiChildFlags_ResizeX | ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened)) {

            static char filename[128];
            static bool showStock = true;
            static bool showPreset = true;
            static bool showCareer = true;
            static bool showEmpty = true;

            if (curCar) {
                ImGui::SetNextItemWidth(-FLT_MIN);
                ImGui::InputText("##filenaem", filename, sizeof(filename));
                auto doImport = ImGui::Button("Import");

                bool keepgoing = true;
                if (curCar->Handle != -1) {
                    keepgoing = false;
                    if (ImGui::BeginPopupModal("Really override?", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
                        ImGui::Text("Are you sure you want to override the existing car record?");
                        ImGui::Separator();

                        if (ImGui::Button("Yes", ImVec2(120, 0))) {
                            ImGui::CloseCurrentPopup();
                            keepgoing = true;
                        }
                        ImGui::SetItemDefaultFocus();
                        ImGui::SameLine();
                        if (ImGui::Button("No", ImVec2(120, 0))) {
                            ImGui::CloseCurrentPopup();
                        }
                        ImGui::EndPopup();
                    }
                }

                if (doImport) {
                    //import : confirmation if handle not -1
                    //basic file browser ?
                    //dont forget to set up handles properly
                    if (curCar->Handle != -1) {
                        ImGui::OpenPopup("Really override?");
                        ImVec2 center = ImGui::GetMainViewport()->GetCenter();
                        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
                    }

                    if (keepgoing) {
#pragma warning (suppress: 4996)
                        auto in = fopen(filename, "r");

                        if (in) {
                            DWORD magic[4];
                            fread(magic, sizeof(magic), 1, in);
                            if (magic[0] == 0x5553464E &&
                                magic[1] == 0x52414343 &&
                                magic[2] == 0x6B646E00 &&
                                magic[3] == 0x74707865) {
                                UnpackCarRecord(in, stable);

                                ImGui::OpenPopup("import_successful");
                                ImVec2 center = ImGui::GetMainViewport()->GetCenter();
                                ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

                            }
                            else {
                                ImGui::OpenPopup("error_magic");
                                ImVec2 center = ImGui::GetMainViewport()->GetCenter();
                                ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
                            }
                            fclose(in);
                        }
                        else {
                            ImGui::OpenPopup("error_file");
                            ImVec2 center = ImGui::GetMainViewport()->GetCenter();
                            ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
                        }
                    }

                }
                //show errors that can be yielded in UnpackCarRecords
                if (ImGui::BeginPopup("error_magic")) {
                    ImGui::Text("Error: wrong magic in file '%s'! It cannot be interpreted as an NFS UC car record!", filename);
                    ImGui::EndPopup();
                }
                if (ImGui::BeginPopup("error_file")) {
                    ImGui::Text("Error: file '%s' does not exist!", filename);
                    ImGui::EndPopup();
                }
                if (ImGui::BeginPopup("error_part")) {
                    ImGui::Text("Error: No more car part records left! Invalidating car record!");
                    ImGui::EndPopup();
                }
                if (ImGui::BeginPopup("error_cust")) {
                    ImGui::Text("Error: No more customization records left! Invalidating car record!");
                    ImGui::EndPopup();
                }
                if (ImGui::BeginPopup("error_career")) {
                    ImGui::Text("Error: No more career records left! Invalidating car record!");
                    ImGui::EndPopup();
                }

                if (ImGui::BeginPopup("import_successful")) {
                    ImGui::Text("Car imported successfully from file '%s'.\nCheck your ingame garage!", filename);
                    ImGui::EndPopup();
                }



                if (curCar->Handle != -1) {
                    ImGui::SameLine();
                    if (ImGui::Button("Export")) {

#pragma warning (suppress: 4996)
                        auto out = fopen(filename, "w");
                        DWORD magic[4] = { 0x5553464E, 0x52414343, 0x6B646E00, 0x74707865 };
                        fwrite(magic, sizeof(magic), 1, out);
                        PackCarRecord(out, stable);

                        fclose(out);

                        ImGui::OpenPopup("export_successful");
                        ImVec2 center = ImGui::GetMainViewport()->GetCenter();
                        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

                        //message "export successful to filepath" or sm
                    }
                    if (ImGui::BeginPopup("export_successful")) {
                        ImGui::Text("Car exported successfully to file '%s'.\nCheck your game directory!", filename);
                        ImGui::EndPopup();
                    }
                }
            }

			ImGui::Checkbox("Stock", &showStock); ImGui::SameLine();
            ImGui::Checkbox("Preset", &showPreset); ImGui::SameLine();
			ImGui::Checkbox("Custom", &showCareer); ImGui::SameLine();
			ImGui::Checkbox("Empty", &showEmpty);

            if (ImGui::BeginChild("##treeeeeee"))

                if (ImGui::BeginTable("##list", 1, ImGuiTableFlags_RowBg)) {
                    static int item_selected_idx = -1;
					for (int i = 0; i < 330; i++) if (
                        ((stable->CarTable[i].FilterBits & FE_CAR_FILTER_LIST_CUSTOMIZABLE) && showCareer) || 
                        ((stable->CarTable[i].FilterBits & FE_CAR_FILTER_LIST_PRESET || stable->CarTable[i].FilterBits & FE_CAR_FILTER_LIST_BONUS) && showPreset) ||
                        ((stable->CarTable[i].FilterBits & FE_CAR_FILTER_LIST_STOCK) && showStock) ||
                        stable->CarTable[i].Handle == -1 && showEmpty)
                    {
                        //stable->CarTable[i]

                        char buf[128];
                        snprintf(buf, sizeof(buf), "[%d] %s", i, (stable->CarTable[i].PresetKey ? AttribEditor::GetCollectionName(presetride, stable->CarTable[i].PresetKey, "") : AttribEditor::GetCollectionName(pvehicle, stable->CarTable[i].VehicleKey, "")));

                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        const bool is_selected = (item_selected_idx == i);
                        if (ImGui::Selectable(buf, is_selected, ImGuiSelectableFlags_SelectOnNav)) {
                            curCar = &stable->CarTable[i];
                            item_selected_idx = i;

                            snprintf(filename, sizeof(filename), "%s", AttribEditor::GetCollectionName(presetride, curCar->PresetKey, ""));
                            if (!*filename && curCar->PresetKey) snprintf(filename, sizeof(filename), "0x%08x", curCar->PresetKey);
                            if (!*filename) snprintf(filename, sizeof(filename), "%s", AttribEditor::GetCollectionName(pvehicle, curCar->VehicleKey, ""));
                            if (!*filename) snprintf(filename, sizeof(filename), "0x%08x", curCar->VehicleKey);
                            snprintf(filename, sizeof(filename), "%s.uccar", filename);
                        }
                    }
                    ImGui::EndTable();
                }

            ImGui::EndChild();

        }
        ImGui::EndChild();
    }

    void EditCar(FEPlayerCarDB* stable) {
        if (ImGui::BeginChild("##editor", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AutoResizeY)) {

            if (curCar && ImGui::BeginTable("##properties", 3, ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersH)) {

                // Push object ID after we entered the table, so table is shared for all objects
                //ImGui::PushID(uid + 1);
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 2.0f); // Default twice larger
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Handle");
                ImGui::TableNextColumn();
                ImGui::InputInt("##handle", (int*)&curCar->Handle);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("FEKey");
                ImGui::TableNextColumn();
                static char FEKeyBuf[64];
                snprintf(FEKeyBuf, sizeof(FEKeyBuf), "%s", AttribEditor::GetCollectionName(frontend, curCar->FEKey, ""));
                if (!*FEKeyBuf && curCar->FEKey) snprintf(FEKeyBuf, sizeof(FEKeyBuf), "0x%08x", curCar->FEKey);
                if (ImGui::InputText("##frontend", FEKeyBuf, sizeof(FEKeyBuf))) {
                    curCar->FEKey = getVltHashTextOrHex(FEKeyBuf);
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("VehicleKey");
                ImGui::TableNextColumn();
                static char PVehicleKeyBuf[64];
                snprintf(PVehicleKeyBuf, sizeof(PVehicleKeyBuf), "%s", AttribEditor::GetCollectionName(pvehicle, curCar->VehicleKey, ""));
                if (!*PVehicleKeyBuf && curCar->VehicleKey) snprintf(PVehicleKeyBuf, sizeof(PVehicleKeyBuf), "0x%08x", curCar->VehicleKey);
                if (ImGui::InputText("##pvehicle", PVehicleKeyBuf, sizeof(PVehicleKeyBuf))) {
                    curCar->VehicleKey = getVltHashTextOrHex(PVehicleKeyBuf);
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("PresetKey");
                ImGui::TableNextColumn();
                static char PresetrideKeyBuf[64];
                snprintf(PresetrideKeyBuf, sizeof(PresetrideKeyBuf), "%s", AttribEditor::GetCollectionName(presetride, curCar->PresetKey, ""));
                if (!*PresetrideKeyBuf && curCar->PresetKey) snprintf(PresetrideKeyBuf, sizeof(PresetrideKeyBuf), "0x%08x", curCar->PresetKey);
                if (ImGui::InputText("##presetride", PresetrideKeyBuf, sizeof(PresetrideKeyBuf))) {
                    curCar->PresetKey = getVltHashTextOrHex(PresetrideKeyBuf);
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Filter");
                ImGui::TableNextColumn();
                EnumFlags((int)&curCar->FilterBits, " \0FE_CAR_FILTER_LIST_STOCK\0FE_CAR_FILTER_LIST_CUSTOMIZABLE\0FE_CAR_FILTER_LIST_SHARED\0FE_CAR_FILTER_LIST_BONUS\0FE_CAR_FILTER_LIST_PRESET\0FE_CAR_FILTER_LIST_PULC\0FE_CAR_FILTER_LIST_MYCARS\0FE_CAR_FILTER_LIST_DEBUG\0FE_CAR_FILTER_AWARDED\0 \0 \0 \0 \0 \0 \0 \0FE_CAR_FILTER_REGION_AMERICA\0FE_CAR_FILTER_REGION_EUROPE\0FE_CAR_FILTER_REGION_JAPAN\0FE_CAR_FILTER_REGION_DEBUG");


                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                bool showCust = false;
                if (0 <= curCar->Customization && curCar->Customization < 70) {
                    showCust = ImGui::TreeNodeEx("Customization", ImGuiTreeNodeFlags_NoTreePushOnOpen);
                }
                else ImGui::Text("Customization");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##customization", ImGuiDataType_S8, &curCar->Customization);

                if (showCust) {
                    curCust = &stable->Customizations[curCar->Customization];
                    ImGui::TreePush("Customization");

                    EditCust(stable);

                    ImGui::TreePop();
                }


                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                bool showCareer = false;
                if (0 <= curCar->CareerHandle && curCar->CareerHandle < 70) {
                    showCareer = ImGui::TreeNodeEx("Career Handle", ImGuiTreeNodeFlags_NoTreePushOnOpen);
                }
                else ImGui::Text("Career Handle");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##careerhandle", ImGuiDataType_S8, &curCar->CareerHandle);

                if (showCareer) {
                    curCareer = &stable->CareerRecords[curCar->CareerHandle];
                    ImGui::TreePush("Career Handle");

                    EditCareer();

                    ImGui::TreePop();
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Is Preset Skin");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##presetskin", ImGuiDataType_S8, &curCar->IsPresetSkin);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Is Pink Slip");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##pinkslip", ImGuiDataType_S8, &curCar->IsPinkSlip);


                //ImGui::PopID();
                ImGui::EndTable();
            }

        }
        ImGui::EndChild();
    }

    void ListCust(FEPlayerCarDB* stable) {
        if (ImGui::BeginChild("##trees", ImVec2(300, 0), ImGuiChildFlags_ResizeX | ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened)) {

            if (ImGui::BeginTable("##list", 1, ImGuiTableFlags_RowBg)) {
                static int item_selected_idx = -1;
                for (int i = 0; i < 70; i++) {
                    char buf[128];

                    snprintf(buf, sizeof(buf), "[%d] %s", i, stable->Customizations[i].Handle == -1 ? "" : GetCarTypeInfoFromHash(stable->Customizations[i].mType)->CarTypeName);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    const bool is_selected = (item_selected_idx == i);
                    if (ImGui::Selectable(buf, is_selected, ImGuiSelectableFlags_SelectOnNav)) {
                        curCust = &stable->Customizations[i];
                        item_selected_idx = i;
                    }
                }
                ImGui::EndTable();
            }

        }
        ImGui::EndChild();
    }

    void EditCust(FEPlayerCarDB* stable) {
        if (ImGui::BeginChild("##editor", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AutoResizeY)) {

            if (curCust && ImGui::BeginTable("##properties", 3, ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersH)) {

                // Push object ID after we entered the table, so table is shared for all objects
                //ImGui::PushID(uid + 1);
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 2.0f); // Default twice larger
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("FirstCarPartRecordIndex");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##FirstCarPartRecordIndex", ImGuiDataType_S16, &curCust->FirstCarPartRecordIndex);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                if (curCust->FirstCarPartRecordIndex != -1 && ImGui::TreeNode("Car Parts")) {
                    short next = curCust->FirstCarPartRecordIndex;
                    while (next != -1) {
                        ImGui::PushID(next);
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::AlignTextToFramePadding();
                        ImGui::Text("[%d]", next);
                        ImGui::TableNextColumn();

                        curPart = &stable->CarParts.mPool[next];
                        next = curPart->mNextElement;
                        EditPart();

                        ImGui::PopID();
                    }
                    ImGui::TreePop();
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("FirstVinylRecordIndex");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##FirstVinylRecordIndex", ImGuiDataType_S16, &curCust->FirstVinylRecordIndex);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                if (ImGui::TreeNode("BluePrint")) {

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("GUID");
                    ImGui::TableNextColumn();
                    ImGui::InputScalarN("##GUID", ImGuiDataType_U16, curCust->mBluePrint.GUID, 5, NULL, NULL, "%04X");

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Creator ID");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##CreatorID", ImGuiDataType_S32, &curCust->mBluePrint.creatorId);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Creator Name");
                    ImGui::TableNextColumn();
                    ImGui::InputText("##CreatorName", curCust->mBluePrint.creatorName, 32);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Share Number");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##ShareNumber", ImGuiDataType_S32, &curCust->mBluePrint.shareNumber);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    if (ImGui::TreeNode("Installed Parts")) {
                        for (int i = 0; i < 115; i++) {
                            ImGui::PushID(i);
                            ImGui::TableNextRow();
                            ImGui::TableNextColumn();
                            ImGui::AlignTextToFramePadding();
                            if (curCust->mBluePrint.InstalledParts[i].part_key == -1) ImGui::Text("%s (stock)", CarPartIDToString(i));
                            else ImGui::Text("%s (%08x)", CarPartIDToString(i), curCust->mBluePrint.InstalledParts[i].part_key);
                            ImGui::TableNextColumn();
                            ImGui::Text("Part Key");
                            ImGui::SameLine();
                            ImGui::InputScalar("##PartKey", ImGuiDataType_S32, &curCust->mBluePrint.InstalledParts[i].part_key, NULL, NULL, NULL, ImGuiInputTextFlags_CharsHexadecimal);

                            ImGui::Text("Kit Num");
                            ImGui::SameLine();
                            ImGui::InputScalar("##KitNum", ImGuiDataType_S32, &curCust->mBluePrint.InstalledParts[i].kit_num);
                            ImGui::PopID();
                        }
                        ImGui::TreePop();
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    if (ImGui::TreeNode("Custom Paints")) {
                        for (int i = 0; i < 12; i++) {
                            ImGui::PushID(i);
                            ImGui::TableNextRow();
                            ImGui::TableNextColumn();
                            ImGui::AlignTextToFramePadding();
                            ImGui::Text("[%d] (%s)", ePaintSlotToString(i), curCust->mBluePrint.customPaintsValid[i] ? "enabled" : "disabled");
                            ImGui::TableNextColumn();
                            //ImGui::Text("Valid");
                            //ImGui::SameLine();
                            //ImGui::InputScalar("##valid", ImGuiDataType_U8, &curCust->mBluePrint.customPaintsValid[i]);
                            ImGui::Checkbox("Valid", &curCust->mBluePrint.customPaintsValid[i]);

                            ImGui::Text("Base Material");
                            ImGui::SameLine(); //TODO enum
                            ImGui::InputScalar("##basemat", ImGuiDataType_U8, &curCust->mBluePrint.partBaseMaterials[i]);

                            ImGui::Text("Group");
                            ImGui::SameLine();
                            ImGui::InputInt("##group", &curCust->mBluePrint.customPaints[i].group, 1, 100, ImGuiInputTextFlags_CharsHexadecimal);
                            //ImGui::InputScalar("##group", ImGuiDataType_S32, &curCust->mBluePrint.customPaints[i].group);

                            ImGui::Text("Hue");
                            ImGui::SameLine();
                            ImGui::InputScalar("##hue", ImGuiDataType_U8, &curCust->mBluePrint.customPaints[i].hue);

                            ImGui::Text("Saturation");
                            ImGui::SameLine();
                            ImGui::InputScalar("##sat", ImGuiDataType_Float, &curCust->mBluePrint.customPaints[i].saturation);

                            ImGui::Text("Variance");
                            ImGui::SameLine();
                            ImGui::InputScalar("##var", ImGuiDataType_Float, &curCust->mBluePrint.customPaints[i].variance);

                            ImGui::PopID();
                        }
                        ImGui::TreePop();
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Blueprint Type");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##bptype", ImGuiDataType_S32, &curCust->mBluePrint.bluePrintType);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Kit Type");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##kittype", ImGuiDataType_S32, &curCust->mBluePrint.kitType);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Kit Num");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##kitNum", ImGuiDataType_S32, &curCust->mBluePrint.kitNum);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Ride Height");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##ridehieght", ImGuiDataType_Float, &curCust->mBluePrint.RideHeight);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    if (ImGui::TreeNode("Vinyl Layers")) {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::AlignTextToFramePadding();
                        ImGui::Text("Num Vinyl Layers");
                        ImGui::TableNextColumn();
                        ImGui::InputScalar("##numvlayers", ImGuiDataType_S32, &curCust->mBluePrint.NumVinylLayers);
                        for (int i = 0; i < 20; i++) {
                            ImGui::PushID(i);
                            ImGui::TableNextRow();
                            ImGui::TableNextColumn();
                            ImGui::AlignTextToFramePadding();
                            ImGui::Text("[%d]", i);
                            ImGui::TableNextColumn();
                            ImGui::Text("Vinyl Part");
                            ImGui::SameLine();
                            ImGui::InputScalar("##PartKey", ImGuiDataType_S16, &curCust->mBluePrint.VinylLayers[i].vinylPart);

                            if (ImGui::TreeNode("Transform")) {
                                //TODO
                                ImGui::TreePop();
                            }

                            if (ImGui::TreeNode("Colors")) {
                                //TODO
                                ImGui::TreePop();
                            }

                            ImGui::Text("Mirrored");
                            ImGui::SameLine();
                            bool mirrored = (curCust->mBluePrint.VinylMirrorBits << i) & 1;
                            if (ImGui::Checkbox("Mirrored", &mirrored)) {
                                curCust->mBluePrint.VinylMirrorBits &= ~(mirrored >> i);
                                curCust->mBluePrint.VinylMirrorBits |= (mirrored >> i);
                            }
                            ImGui::PopID();
                        }
                        ImGui::TreePop();
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    if (ImGui::TreeNode("Decal Layers")) {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::AlignTextToFramePadding();
                        ImGui::Text("Num Decal Layers");
                        ImGui::TableNextColumn();
                        ImGui::InputScalar("##numdlayers", ImGuiDataType_S32, &curCust->mBluePrint.NumDecalLayers);
                        for (int i = 0; i < 20; i++) {
                            ImGui::PushID(i);
                            ImGui::TableNextRow();
                            ImGui::TableNextColumn();
                            ImGui::AlignTextToFramePadding();
                            ImGui::Text("[%d]", i);
                            ImGui::TableNextColumn();
                            ImGui::Text("Decal Part");
                            ImGui::SameLine();
                            ImGui::InputScalar("##PartKey", ImGuiDataType_S16, &curCust->mBluePrint.DecalLayers[i].decalPart);

                            if (ImGui::TreeNode("Transform")) {
                                //TODO
                                ImGui::TreePop();
                            }

                            if (ImGui::TreeNode("Color")) {
                                //TODO
                                ImGui::TreePop();
                            }

                            ImGui::Text("Mirrored");
                            ImGui::SameLine();
                            bool mirrored = (curCust->mBluePrint.DecalMirrorBits << i) & 1;
                            if (ImGui::Checkbox("Mirrored", &mirrored)) {
                                curCust->mBluePrint.DecalMirrorBits &= ~(mirrored >> i);
                                curCust->mBluePrint.DecalMirrorBits |= (mirrored >> i);
                            }
                            ImGui::PopID();
                        }
                        ImGui::TreePop();
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Livery ID");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##liveryid", ImGuiDataType_S32, &curCust->mBluePrint.LiveryID);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    if (ImGui::TreeNode("Morph Values")) {
                        for (int i = 0; i < 40; i++) {
                            ImGui::PushID(i);
                            ImGui::TableNextRow();
                            ImGui::TableNextColumn();
                            ImGui::AlignTextToFramePadding();
                            ImGui::Text(AutosculptRegionIDToString(i));
                            ImGui::TableNextColumn();
                            ImGui::InputScalarN("##zones", ImGuiDataType_U8, curCust->mBluePrint.MorphValues[i], 11);
                            ImGui::PopID();
                        }
                        ImGui::TreePop();
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    if (ImGui::TreeNode("Physics Tuning")) {
                        for (int i = 0; i < 32; i++) {
                            ImGui::PushID(i);
                            ImGui::TableNextRow();
                            ImGui::TableNextColumn();
                            ImGui::AlignTextToFramePadding();
                            ImGui::Text("[%d]", i);
                            ImGui::TableNextColumn();
                            ImGui::InputScalar("##phys", ImGuiDataType_Float, &curCust->mBluePrint.PhysicsTuning[i]);
                            ImGui::PopID();
                        }
                        ImGui::TreePop();
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Type");
                    ImGui::TableNextColumn();
                    static char blueprinttype[64];
                    snprintf(blueprinttype, sizeof(blueprinttype), "%s", GetCarTypeInfoFromHash(curCust->mBluePrint.Type)->CarTypeName);
                    if (!*blueprinttype && curCust->mBluePrint.Type) snprintf(blueprinttype, sizeof(blueprinttype), "0x%08x", curCust->mBluePrint.Type);
                    if (ImGui::InputText("##Type", blueprinttype, sizeof(blueprinttype))) {
                        curCust->mBluePrint.Type = getBinHashTextOrHex(blueprinttype);
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Vinyl Finish");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##vinylf", ImGuiDataType_S32, &curCust->mBluePrint.vinylFinish);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Preset Ride");
                    ImGui::TableNextColumn();
                    static char PresetRideKeyBuf[64];
                    snprintf(PresetRideKeyBuf, sizeof(PresetRideKeyBuf), "%s", AttribEditor::GetCollectionName(presetride, curCust->mBluePrint.PresetRide, ""));
                    if (!*PresetRideKeyBuf && curCust->mBluePrint.PresetRide) snprintf(PresetRideKeyBuf, sizeof(PresetRideKeyBuf), "0x%08x", curCust->mBluePrint.PresetRide);
                    if (ImGui::InputText("##PresetRide", PresetRideKeyBuf, sizeof(PresetRideKeyBuf))) {
                        curCust->mBluePrint.PresetRide = getVltHashTextOrHex(PresetRideKeyBuf);
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    if (ImGui::TreeNode("Removed Parts")) {
                        for (int i = 0; i < 4; i++) {
                            ImGui::PushID(i);
                            ImGui::TableNextRow();
                            ImGui::TableNextColumn();
                            ImGui::AlignTextToFramePadding();
                            ImGui::Text("[%d]", i);
                            ImGui::TableNextColumn();
                            ImGui::InputScalar("##rp", ImGuiDataType_S32, &curCust->mBluePrint.RemovedParts[i]);
                            ImGui::PopID();
                        }
                        ImGui::TreePop();
                    }



                    ImGui::TreePop();
                }
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                if (ImGui::TreeNode("BodykitInfo")) {

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Installed Kit Type");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##InstalledType", ImGuiDataType_U32, &curCust->mBodykitInfo.installedType);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Installed Kit Num");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##InstalledNum", ImGuiDataType_U32, &curCust->mBodykitInfo.installedKitNum);

                    for (int i = 0; i < 4; i++) {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::AlignTextToFramePadding();
                        ImGui::Text("Inventory[%d]", i);
                        ImGui::TableNextColumn();
                        ImGui::PushID(i);
                        ImGui::InputScalar("##inv", ImGuiDataType_U32, &curCust->mBodykitInfo.inventory[i]);
                        ImGui::PopID();
                    }

                    ImGui::TreePop();
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                if (ImGui::TreeNode("Tunings 0")) {
                    for (int i = 0; i < 7; i++) {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::AlignTextToFramePadding();
                        ImGui::Text("Value[%d]", i);
                        ImGui::TableNextColumn();
                        ImGui::PushID(i);
                        ImGui::InputScalar("##inv", ImGuiDataType_Float, &curCust->Tunings[0].Value[i]);
                        ImGui::PopID();
                    }
                    ImGui::TreePop();
                }
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                if (ImGui::TreeNode("Tunings 1")) {
                    for (int i = 0; i < 7; i++) {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::AlignTextToFramePadding();
                        ImGui::Text("Value[%d]", i);
                        ImGui::TableNextColumn();
                        ImGui::PushID(i);
                        ImGui::InputScalar("##inv", ImGuiDataType_Float, &curCust->Tunings[1].Value[i]);
                        ImGui::PopID();
                    }
                    ImGui::TreePop();
                }
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                if (ImGui::TreeNode("Tunings 2")) {
                    for (int i = 0; i < 7; i++) {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::AlignTextToFramePadding();
                        ImGui::Text("Value[%d]", i);
                        ImGui::TableNextColumn();
                        ImGui::PushID(i);
                        ImGui::InputScalar("##inv", ImGuiDataType_Float, &curCust->Tunings[2].Value[i]);
                        ImGui::PopID();
                    }
                    ImGui::TreePop();
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("ActiveTuning");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##ActiveTuning", ImGuiDataType_U32, &curCust->ActiveTuning);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Preset");
                ImGui::TableNextColumn();
                static char PresetKeyBuf[64];
                snprintf(PresetKeyBuf, sizeof(PresetKeyBuf), "%s", AttribEditor::GetCollectionName(presetride, curCust->Preset, ""));
                if (!*PresetKeyBuf && curCust->Preset) snprintf(PresetKeyBuf, sizeof(PresetKeyBuf), "0x%08x", curCust->Preset);
                if (ImGui::InputText("##Preset", PresetKeyBuf, sizeof(PresetKeyBuf))) {
                    curCust->Preset = getVltHashTextOrHex(PresetKeyBuf);
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Handle");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##Handle", ImGuiDataType_S8, &curCust->Handle);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Type");
                ImGui::TableNextColumn();

                static char PVehicleKeyBuf[64]; //UPPERCASE CARTYPEINFO BINHASH
                snprintf(PVehicleKeyBuf, sizeof(PVehicleKeyBuf), "%s", GetCarTypeInfoFromHash(curCust->mType)->CarTypeName);
                if (!*PVehicleKeyBuf && curCust->mType) snprintf(PVehicleKeyBuf, sizeof(PVehicleKeyBuf), "0x%08x", curCust->mType);
                if (ImGui::InputText("##pvehicle", PVehicleKeyBuf, sizeof(PVehicleKeyBuf))) {
                    curCust->mType = getBinHashTextOrHex(PVehicleKeyBuf);
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                if (ImGui::TreeNode("Paint SV")) {
                    for (int i = 0; i < 12; i++) {
                        ImGui::PushID(i);
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::AlignTextToFramePadding();
                        ImGui::Text("s[%d]", i);
                        ImGui::TableNextColumn();
                        ImGui::InputScalar("##inv", ImGuiDataType_U8, &curCust->mPaint[i].s);

                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::AlignTextToFramePadding();
                        ImGui::Text("v[%d]", i);
                        ImGui::TableNextColumn();
                        ImGui::InputScalar("##inv", ImGuiDataType_U8, &curCust->mPaint[i].v);
                        ImGui::PopID();
                    }
                    ImGui::TreePop();
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("OnlineType");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##OnlineType", ImGuiDataType_S32, &curCust->mOnlineType);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("BlueprintTier");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##BlueprintTier", ImGuiDataType_U8, &curCust->mBlueprintTier);


                //ImGui::PopID();
                ImGui::EndTable();
            }

        }
        ImGui::EndChild();
    }

    void ListCareer(FEPlayerCarDB* stable) {
        if (ImGui::BeginChild("##trees", ImVec2(300, 0), ImGuiChildFlags_ResizeX | ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened)) {

            if (ImGui::BeginTable("##list", 1, ImGuiTableFlags_RowBg)) {
                static int item_selected_idx = -1;
                for (int i = 0; i < 70; i++) {
                    char buf[128];
                    snprintf(buf, sizeof(buf), "[%d] %d", i, stable->CareerRecords[i].Handle);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    const bool is_selected = (item_selected_idx == i);
                    if (ImGui::Selectable(buf, is_selected, ImGuiSelectableFlags_SelectOnNav)) {
                        curCareer = &stable->CareerRecords[i];
                        item_selected_idx = i;
                    }
                }
                ImGui::EndTable();
            }

        }
        ImGui::EndChild();
    }

    void EditCareer() {
        if (ImGui::BeginChild("##editor", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AutoResizeY)) {

            if (curCareer && ImGui::BeginTable("##properties", 3, ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersH)) {

                // Push object ID after we entered the table, so table is shared for all objects
                //ImGui::PushID(uid + 1);
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 2.0f); // Default twice larger
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Handle");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##Handle", ImGuiDataType_S8, &curCareer->Handle);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Max Busted");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##MaxBusted", ImGuiDataType_U8, &curCareer->TheImpoundData.mMaxBusted);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Times Busted");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##TimesBusted", ImGuiDataType_S8, &curCareer->TheImpoundData.mTimesBusted);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Vehicle Heat");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##VehicleHeat", ImGuiDataType_Float, &curCareer->VehicleHeat);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("HasNeverBeenInHub");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##HasNeverBeenInHub", ImGuiDataType_S8, &curCareer->HasNeverBeenInHub);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Bounty");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##Bounty", ImGuiDataType_U32, &curCareer->Bounty);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("NumEvadedPursuits");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##NumEvadedPursuits", ImGuiDataType_U16, &curCareer->NumEvadedPursuits);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("NumBustedPursuits");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##NumBustedPursuits", ImGuiDataType_U16, &curCareer->NumBustedPursuits);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("DamageLevel");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##DamageLevel", ImGuiDataType_Float, &curCareer->DamageLevel);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("DamageCost");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##DamageCost", ImGuiDataType_S32, &curCareer->DamageCost);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                if (ImGui::TreeNode("Unserved Infractions")) {

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Speeding");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Speeding", ImGuiDataType_U16, &curCareer->UnservedInfractions.Speeding);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Racing");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Racing", ImGuiDataType_U16, &curCareer->UnservedInfractions.Racing);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Reckless");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Reckless", ImGuiDataType_U16, &curCareer->UnservedInfractions.Reckless);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Assault");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Assault", ImGuiDataType_U16, &curCareer->UnservedInfractions.Assault);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("HitAndRun");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##HitAndRun", ImGuiDataType_U16, &curCareer->UnservedInfractions.HitAndRun);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Damage");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Damage", ImGuiDataType_U16, &curCareer->UnservedInfractions.Damage);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Resist");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Resist", ImGuiDataType_U16, &curCareer->UnservedInfractions.Resist);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("OffRoad");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##OffRoad", ImGuiDataType_U16, &curCareer->UnservedInfractions.OffRoad);

                    ImGui::TreePop();
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                if (ImGui::TreeNode("Served Infractions")) {

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Speeding");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Speeding", ImGuiDataType_U16, &curCareer->ServedInfractions.Speeding);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Racing");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Racing", ImGuiDataType_U16, &curCareer->ServedInfractions.Racing);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Reckless");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Reckless", ImGuiDataType_U16, &curCareer->ServedInfractions.Reckless);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Assault");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Assault", ImGuiDataType_U16, &curCareer->ServedInfractions.Assault);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("HitAndRun");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##HitAndRun", ImGuiDataType_U16, &curCareer->ServedInfractions.HitAndRun);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Damage");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Damage", ImGuiDataType_U16, &curCareer->ServedInfractions.Damage);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Resist");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##Resist", ImGuiDataType_U16, &curCareer->ServedInfractions.Resist);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("OffRoad");
                    ImGui::TableNextColumn();
                    ImGui::InputScalar("##OffRoad", ImGuiDataType_U16, &curCareer->ServedInfractions.OffRoad);

                    ImGui::TreePop();
                }




                //ImGui::PopID();
                ImGui::EndTable();
            }

        }
        ImGui::EndChild();
    }

    void ListParts(FEPlayerCarDB* stable) {
        if (ImGui::BeginChild("##trees", ImVec2(300, 0), ImGuiChildFlags_ResizeX | ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened)) {

            if (ImGui::BeginTable("##list", 1, ImGuiTableFlags_RowBg)) {
                static int item_selected_idx = -1;
                for (int i = 0; i < 9500; i++) {
                    char buf[128];
                    snprintf(buf, sizeof(buf), "[%d] %d", i, stable->CarParts.mPool[i].mValue);

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    const bool is_selected = (item_selected_idx == i);
                    if (ImGui::Selectable(buf, is_selected, ImGuiSelectableFlags_SelectOnNav)) {
                        curPart = &stable->CarParts.mPool[i];
                        item_selected_idx = i;
                    }
                }
                ImGui::EndTable();
            }

        }
        ImGui::EndChild();
    }

    void EditPart() {
        if (ImGui::BeginChild("##editor", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AutoResizeY)) {

            if (curPart && ImGui::BeginTable("##properties", 3, ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersH)) {

                // Push object ID after we entered the table, so table is shared for all objects
                //ImGui::PushID(uid + 1);
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 2.0f); // Default twice larger
                ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Value");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##Value", ImGuiDataType_S32, &curPart->mValue);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("NextElement");
                ImGui::TableNextColumn();
                ImGui::InputScalar("##NextElement", ImGuiDataType_U16, &curPart->mNextElement);

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Kit");
                unsigned short kit = curPart->mKit & 0x3fff;
                ImGui::TableNextColumn();
                if (ImGui::InputScalar("##Kit", ImGuiDataType_U16, &kit)) curPart->mKit = kit;

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Carbon");
                byte Carbon = curPart->mCarbon & 0x1;
                ImGui::TableNextColumn();
                if (ImGui::InputScalar("##Carbon", ImGuiDataType_U8, &Carbon)) curPart->mCarbon = Carbon;

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("DLC");
                byte DLC = curPart->mKit & 0x1;
                ImGui::TableNextColumn();
                if (ImGui::InputScalar("##DLC", ImGuiDataType_U8, &DLC)) curPart->mDLC = DLC;

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Unknown");
                ImGui::TableNextColumn();
                ImGui::InputInt("##unk", &curPart->unknown, 1, 100, ImGuiInputTextFlags_CharsHexadecimal);
                //ImGui::InputScalar("##unk", ImGuiDataType_S32, &curPart->unknown);

                //ImGui::PopID();
                ImGui::EndTable();
            }

        }
        ImGui::EndChild();
    }

    void ShowCarStableEditor(bool* doEditor) {
        if (!*UserProfile_Player1) return;

        auto stable = (FEPlayerCarDB*)(*UserProfile_Player1 + 0x88);

        if (ImGui::Begin("Car Stable Editor", doEditor)) {
            int used_cars = 0;
            for (int i = 0; i < 330; i++) if (stable->CarTable[i].Handle != -1) used_cars++;
            //ImGui::Text("Car stable at %08X", stable);
            //ImGui::Text("Car stable - cars at %08X (%d/330, %.1f%%)", &stable->CarTable, used_cars, (used_cars*100)/330.0f);

            int used_cust = 0;
            for (int i = 0; i < 70; i++) if (stable->Customizations[i].Handle != -1) used_cust++;
            //ImGui::Text("Car stable - customization at %08X (%d/70, %.1f%%)", &stable->Customizations, used_cust, (used_cust * 100) / 70.0f);

            int used_career = 0;
            for (int i = 0; i < 70; i++) if (stable->CareerRecords[i].Handle != -1) used_career++;
            //ImGui::Text("Car stable - career at %08X (%d/70, %.1f%%)", &stable->CareerRecords, used_career, (used_career * 100) / 70.0f);

            int used_parts = 0;
            for (int i = 0; i < 9500; i++) if (stable->CarParts.mPool[i].mValue != -1) used_parts++;
            //ImGui::Text("Car stable - parts at %08X (%d/9500, %.1f%%)", &stable->CarParts, used_parts, (used_parts * 100) / 9500.0f);
            //ImGui::Text("Car stable - misc data at %08X", &stable->SoldHistoryBounty);


            if (ImGui::BeginTabBar("##tabs")) {
                char buf[128];
                snprintf(buf, sizeof(buf), "Cars (%d/330, %.1f%%)", used_cars, (used_cars * 100) / 330.0f);
                if (ImGui::BeginTabItem(buf)) {
                    ListCars(stable);
                    ImGui::SameLine();
                    if (ImGui::BeginChild("##j", ImVec2(0, 0), ImGuiChildFlags_NavFlattened)) {
                        EditCar(stable);
                    }
                    ImGui::EndChild();
                    ImGui::EndTabItem();
                }

                snprintf(buf, sizeof(buf), "Customization (%d/70, %.1f%%)", used_cust, (used_cust * 100) / 70.0f);
                if (ImGui::BeginTabItem(buf)) {
                    ListCust(stable);
                    ImGui::SameLine();
                    if (ImGui::BeginChild("##j", ImVec2(0, 0), ImGuiChildFlags_NavFlattened)) {
                        EditCust(stable);
                    }
                    ImGui::EndChild();
                    ImGui::EndTabItem();
                }

                snprintf(buf, sizeof(buf), "Career (%d/70, %.1f%%)", used_career, (used_career * 100) / 70.0f);
                if (ImGui::BeginTabItem(buf)) {
                    ListCareer(stable);
                    ImGui::SameLine();
                    if (ImGui::BeginChild("##j", ImVec2(0, 0), ImGuiChildFlags_NavFlattened)) {
                        EditCareer();
                    }
                    ImGui::EndChild();
                    ImGui::EndTabItem();
                }

                snprintf(buf, sizeof(buf), "Parts (%d/9500, %.1f%%)", used_parts, (used_parts * 100) / 9500.0f);
                if (ImGui::BeginTabItem(buf)) {
                    ListParts(stable);
                    ImGui::SameLine();
                    if (ImGui::BeginChild("##j", ImVec2(0, 0), ImGuiChildFlags_NavFlattened)) {
                        EditPart();
                    }
                    ImGui::EndChild();
                    ImGui::EndTabItem();
                }


                ImGui::EndTabBar();
            }

        }
        ImGui::End();
    }

}