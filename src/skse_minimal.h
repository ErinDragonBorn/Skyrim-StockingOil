#pragma once
#include <cstdint>

// Minimal SKSE64 ABI compatible with Skyrim SE 1.5.97 (SKSE64 2.0.17 - 2.0.20)
using PluginHandle = uint32_t;

struct PluginInfo
{
    enum { kInfoVersion = 1 };
    uint32_t    infoVersion;
    const char* name;
    uint32_t    version;
};

struct SKSEInterface
{
    uint32_t skseVersion;
    uint32_t runtimeVersion;
    uint32_t editorVersion;
    uint32_t isEditor;
    void* (*QueryInterface)(uint32_t id);
    PluginHandle (*GetPluginHandle)(void);
    uint32_t (*GetReleaseIndex)(void);
    const void* (*GetPluginInfo)(const char* name);
};

enum
{
    kInterface_Invalid = 0,
    kInterface_Scaleform,
    kInterface_Papyrus,
    kInterface_Serialization,
    kInterface_Task,
    kInterface_Messaging,
    kInterface_Object,
    kInterface_Trampoline,
    kInterface_Max
};

struct SKSEMessagingInterface
{
    struct Message
    {
        const char* sender;
        uint32_t    type;
        uint32_t    dataLen;
        void*       data;
    };

    using EventCallback = void (*)(Message* msg);

    enum { kInterfaceVersion = 2 };

    enum
    {
        kMessage_PostLoad = 0,
        kMessage_PostPostLoad,
        kMessage_PreLoadGame,
        kMessage_PostLoadGame,
        kMessage_SaveGame,
        kMessage_DeleteGame,
        kMessage_InputLoaded,
        kMessage_NewGame,
        kMessage_DataLoaded
    };

    uint32_t interfaceVersion;
    bool (*RegisterListener)(PluginHandle listener, const char* sender, EventCallback handler);
    bool (*Dispatch)(PluginHandle sender, uint32_t messageType, void* data, uint32_t dataLen, const char* receiver);
};

// SKSE64 2.2.x (AE 1.6.x) PluginVersionData struct (exact 0x350-byte ABI)
struct SKSEPluginVersionData
{
    uint32_t dataVersion;            // 0x000 (must be 1)
    uint32_t pluginVersion;          // 0x004
    char     pluginName[256];        // 0x008
    char     author[256];            // 0x108
    char     supportEmail[252];      // 0x208
    uint32_t versionIndependenceEx;  // 0x304 (bit 0 = kVersionIndependenceEx_NoStructUse)
    uint32_t versionIndependence;    // 0x308 (bit 0 = AddressLibrary, bit 2 = StructsPost629)
    uint32_t compatibleVersions[16]; // 0x30C
    uint32_t seVersionRequired;      // 0x34C
};
static_assert(sizeof(SKSEPluginVersionData) == 0x350, "SKSEPluginVersionData must be 0x350 bytes");

// Skyrim SE 1.5.97 + AE 1.6.x runtime RVAs & struct offsets
namespace SkyrimRuntime
{
    // Verified Address Library IDs (CommonLibSSE-NG)
    constexpr uint64_t ID_SE_BSLightingShader_Vtbl = 305261;
    constexpr uint64_t ID_AE_BSLightingShader_Vtbl = 255053;
    constexpr uint64_t ID_SE_PlayerCharacter_Ptr   = 517014;
    constexpr uint64_t ID_AE_PlayerCharacter_Ptr   = 403521;
    constexpr uint64_t ID_SE_Renderer_Singleton    = 524907;
    constexpr uint64_t ID_AE_Renderer_Singleton    = 411393;

    // Runtime-resolved RVAs (default to verified SE 1.5.97 values)
    inline uintptr_t RVA_BSLightingShader_Vtbl     = 0x1864DE8;
    inline uintptr_t RVA_PlayerCharacter_Singleton = 0x2F26EF8;
    inline uintptr_t RVA_Renderer_Singleton        = 0x3028490;
    inline bool      IsAE                          = false;

    // BSGraphics::Renderer -> RendererData (+0x10) -> forwarder (+0x38), context (+0x40)
    constexpr size_t OFF_Renderer_Device           = 0x48;
    constexpr size_t OFF_Renderer_Context          = 0x50;

    constexpr size_t IDX_BSLightingShader_SetupGeometry = 6;
    constexpr size_t IDX_TESObjectREFR_GetBiped2        = 0x7F;

    // Struct field offsets (identical on SE 1.5.97 and AE 1.6.x)
    constexpr size_t OFF_BSRenderPass_ShaderProperty = 0x08;
    constexpr size_t OFF_BSRenderPass_Geometry       = 0x10;

    constexpr size_t OFF_NiObjectNET_Name            = 0x10; // BSFixedString (const char*)
    constexpr size_t OFF_NiTexture_Name              = 0x20; // NiTexture::name (after FormatPrefs 0x10..0x1F)
    constexpr size_t OFF_NiAVObject_Parent           = 0x30; // NiNode*
    constexpr size_t OFF_NiAVObject_UserData         = 0xF8; // TESObjectREFR* (SE & AE)

    constexpr size_t OFF_BipedAnim_Objects           = 0x10; // BIPOBJECT objects[42]
    constexpr size_t SIZE_BIPOBJECT                  = 0x78;
    constexpr size_t COUNT_BIPED_OBJECTS             = 42;
    constexpr size_t OFF_BIPOBJECT_Item              = 0x00; // TESForm*
    constexpr size_t OFF_BIPOBJECT_PartClone         = 0x20; // NiAVObject*

    constexpr size_t OFF_TESForm_FormType            = 0x1A; // uint8_t (26 == kArmor)
    constexpr size_t OFF_TESObjectARMO_FullName      = 0x38; // TESFullName (0x30) + fullName (0x08)
    constexpr uint8_t FORMTYPE_Armor                 = 26;

    constexpr size_t OFF_BSShaderProperty_Flags      = 0x38; // uint64_t, bit 1 = kSkinned
    constexpr size_t OFF_BSShaderProperty_Material   = 0x78; // BSShaderMaterial*

    constexpr size_t OFF_BSLightingMat_DiffuseTex    = 0x48; // NiSourceTexture* (inherits NiTexture -> name at +0x20)
    constexpr size_t OFF_BSLightingMat_TextureSet    = 0x78; // BSTextureSet*

    constexpr uint64_t FLAG_Skinned                  = (1ULL << 1);
    constexpr uint64_t FLAG_Face                     = (1ULL << 10);
    constexpr uint64_t FLAG_ModelSpaceNormals        = (1ULL << 12);
    constexpr uint64_t FLAG_EyeReflect               = (1ULL << 17);
    constexpr uint64_t FLAG_HairTint                 = (1ULL << 18);
    constexpr uint64_t FLAG_FaceGenRGBTint           = (1ULL << 21);
    constexpr uint64_t FLAG_BodyFaceHairMask         = FLAG_Face | FLAG_ModelSpaceNormals | FLAG_EyeReflect | FLAG_HairTint | FLAG_FaceGenRGBTint;
}
// Keep alias for existing references
namespace Skyrim1597 = SkyrimRuntime;
