#ifndef GDI_H
#define GDI_H

#define GDI_MAX_RENDER_TARGET_COUNT 4
#define GDI_MAX_BIND_GROUP_COUNT 4
#define GDI_MAX_VTX_BUFFER_COUNT 4

/* Misc */
typedef union {
    u32 ID;
    struct {
        u16 Index;
        u16 Generation;
    };
} gdi_id;

Meta()
typedef enum {
    GDI_DEVICE_TYPE_UNKNOWN Tags(vk: VK_PHYSICAL_DEVICE_TYPE_OTHER),
    GDI_DEVICE_TYPE_INTEGRATED Tags(vk: VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU),
    GDI_DEVICE_TYPE_DISCRETE Tags(vk: VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
} gdi_device_type;

/* Enums */
Meta()
typedef enum {
    GDI_FORMAT_NONE Tags(size: 0, vk: VK_FORMAT_UNDEFINED),
    GDI_FORMAT_R8_UNORM Tags(size: 1, vk: VK_FORMAT_R8_UNORM),
    GDI_FORMAT_R8G8_UNORM Tags(size: 2, vk: VK_FORMAT_R8G8_UNORM),
    GDI_FORMAT_R8G8B8_UNORM Tags(size: 3, vk: VK_FORMAT_R8G8B8_UNORM),
    GDI_FORMAT_R8G8B8A8_UNORM Tags(HasSRGB, size: 4, vk: VK_FORMAT_R8G8B8A8_UNORM),
    GDI_FORMAT_B8G8R8A8_UNORM Tags(HasSRGB, size: 4, vk: VK_FORMAT_B8G8R8A8_UNORM),
    GDI_FORMAT_R8G8B8A8_SRGB Tags(HasSRGB, size: 4, vk: VK_FORMAT_R8G8B8A8_SRGB),
    GDI_FORMAT_B8G8R8A8_SRGB Tags(HasSRGB, size: 4, vk: VK_FORMAT_B8G8R8A8_SRGB),
    GDI_FORMAT_R32_FLOAT Tags(size: 4, vk: VK_FORMAT_R32_SFLOAT),
    GDI_FORMAT_R32G32_FLOAT Tags(size: 8, vk: VK_FORMAT_R32G32_SFLOAT),
    GDI_FORMAT_R32G32B32_FLOAT Tags(size: 12, vk: VK_FORMAT_R32G32B32_SFLOAT),
    GDI_FORMAT_R32G32B32A32_FLOAT Tags(size: 16, vk: VK_FORMAT_R32G32B32A32_SFLOAT),
    GDI_FORMAT_R32_UINT Tags(size: 4, vk: VK_FORMAT_R32_UINT),
    GDI_FORMAT_R32G32_UINT Tags(size: 8, vk: VK_FORMAT_R32G32_UINT),
    GDI_FORMAT_D32_FLOAT Tags(HasDepth, size: 4, vk: VK_FORMAT_D32_SFLOAT)
} gdi_format;

enum {
    GDI_TEXTURE_USAGE_NONE = 0,
    GDI_TEXTURE_USAGE_SAMPLED = (1 << 0),
    GDI_TEXTURE_USAGE_DEPTH = (1 << 1),
    GDI_TEXTURE_USAGE_RENDER_TARGET = (1 << 2),
    GDI_TEXTURE_USAGE_STORAGE = (1 << 3),
    GDI_TEXTURE_USAGE_READBACK = (1 << 4)
};
typedef u32 gdi_texture_usage;

enum {
    GDI_BUFFER_USAGE_NONE = 0,
    GDI_BUFFER_USAGE_VTX = (1 << 0),
    GDI_BUFFER_USAGE_IDX = (1 << 1),
    GDI_BUFFER_USAGE_CONSTANT = (1 << 2),
    GDI_BUFFER_USAGE_STORAGE = (1 << 3),
    GDI_BUFFER_USAGE_READBACK = (1 << 4),
    GDI_BUFFER_USAGE_DYNAMIC = (1 << 5),
    GDI_BUFFER_USAGE_INDIRECT = (1 << 6)
};
typedef u32 gdi_buffer_usage;

enum {
    GDI_SHUTDOWN_FLAG_NONE = 0,
    GDI_SHUTDOWN_FLAG_FREE_RESOURCES = (1 << 0)
};
typedef u32 gdi_shutdown_flags;

Meta()
typedef enum {
    GDI_FILTER_NEAREST,
    GDI_FILTER_LINEAR
} gdi_filter;

Meta()
typedef enum {
    GDI_ADDRESS_MODE_REPEAT Tags(vk: VK_SAMPLER_ADDRESS_MODE_REPEAT),
    GDI_ADDRESS_MODE_CLAMP Tags(vk: VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE),
    GDI_ADDRESS_MODE_BORDER Tags(vk: VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER)
} gdi_address_mode;

Meta()
typedef enum {
    GDI_BIND_GROUP_TYPE_NONE Tags(vk: -1),
    GDI_BIND_GROUP_TYPE_CONSTANT_BUFFER Tags(vk: VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, buffer),
    GDI_BIND_GROUP_TYPE_TEXTURE Tags(vk: VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, texture),
    GDI_BIND_GROUP_TYPE_SAMPLER Tags(vk: VK_DESCRIPTOR_TYPE_SAMPLER),
    GDI_BIND_GROUP_TYPE_STORAGE_BUFFER Tags(vk: VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, writable, buffer),
    GDI_BIND_GROUP_TYPE_STORAGE_TEXTURE Tags(vk: VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, writable, texture),
    GDI_BIND_GROUP_TYPE_COUNT
} gdi_bind_group_type;

Meta()
typedef enum {
    GDI_COMPARE_FUNC_NONE Tags(vk: VK_COMPARE_OP_NEVER),
    GDI_COMPARE_FUNC_LESS Tags(vk: VK_COMPARE_OP_LESS),
    GDI_COMPARE_FUNC_LEQUAL Tags(vk: VK_COMPARE_OP_LESS_OR_EQUAL),
    GDI_COMPARE_FUNC_GREATER Tags(vk: VK_COMPARE_OP_GREATER),
    GDI_COMPARE_FUNC_GEQUAL Tags(vk: VK_COMPARE_OP_GREATER_OR_EQUAL),
    GDI_COMPARE_FUNC_EQUAL Tags(vk: VK_COMPARE_OP_EQUAL),
    GDI_COMPARE_FUNC_NOT_EQUAL Tags(vk: VK_COMPARE_OP_NOT_EQUAL),
    GDI_COMPARE_FUNC_ALWAYS Tags(vk: VK_COMPARE_OP_ALWAYS)
} gdi_compare_func;

Meta()
typedef enum {
    GDI_IDX_FORMAT_NONE Tags(vk: -1),
    GDI_IDX_FORMAT_16_BIT Tags(vk: VK_INDEX_TYPE_UINT16),
    GDI_IDX_FORMAT_32_BIT Tags(vk: VK_INDEX_TYPE_UINT32)
} gdi_idx_format;

Meta()
typedef enum {
    GDI_VERTEX_INPUT_RATE_VERTEX Tags(vk: VK_VERTEX_INPUT_RATE_VERTEX),
    GDI_VERTEX_INPUT_RATE_INSTANCE Tags(vk: VK_VERTEX_INPUT_RATE_INSTANCE)
} gdi_vertex_input_rate;

Meta()
typedef enum {
    GDI_PRIMITIVE_TRIANGLE Tags(vk: VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST),
    GDI_PRIMITIVE_LINE Tags(vk: VK_PRIMITIVE_TOPOLOGY_LINE_LIST)
} gdi_primitive;

Meta()
typedef enum {
    GDI_CULL_MODE_NONE Tags(vk: VK_CULL_MODE_NONE),
    GDI_CULL_MODE_BACK Tags(vk: VK_CULL_MODE_BACK_BIT),
    GDI_CULL_MODE_FRONT Tags(vk: VK_CULL_MODE_FRONT_BIT)
} gdi_cull_mode;

Meta()
typedef enum {
    GDI_BLEND_ZERO Tags(vk: VK_BLEND_FACTOR_ZERO),
    GDI_BLEND_ONE Tags(vk: VK_BLEND_FACTOR_ONE),
    GDI_BLEND_SRC_COLOR Tags(vk: VK_BLEND_FACTOR_SRC_COLOR),
    GDI_BLEND_INV_SRC_COLOR Tags(vk: VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR),
    GDI_BLEND_DST_COLOR Tags(vk: VK_BLEND_FACTOR_DST_COLOR),
    GDI_BLEND_INV_DST_COLOR Tags(vk: VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR),
    GDI_BLEND_SRC_ALPHA Tags(vk: VK_BLEND_FACTOR_SRC_ALPHA),
    GDI_BLEND_INV_SRC_ALPHA Tags(vk: VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA),
    GDI_BLEND_DST_ALPHA Tags(vk: VK_BLEND_FACTOR_DST_ALPHA),
    GDI_BLEND_INV_DST_ALPHA Tags(vk: VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA)
} gdi_blend;

typedef enum {
    GDI_DRAW_TYPE_NONE,
    GDI_DRAW_TYPE_IDX,
    GDI_DRAW_TYPE_VTX,
    GDI_DRAW_TYPE_IDX_INDIRECT,
    GDI_DRAW_TYPE_VTX_INDIRECT,
    GDI_DRAW_TYPE_IDX_INDIRECT_COUNT,
    GDI_DRAW_TYPE_VTX_INDIRECT_COUNT
} gdi_draw_type;

typedef struct {
    u32 VtxCount;
    u32 InstanceCount;
    u32 VtxOffset;
    u32 InstanceOffset;
} gdi_indirect_draw_info;

typedef struct {
    u32 IdxCount;
    u32 InstanceCount;
    u32 IdxOffset;
    u32 VtxOffset;
    u32 InstanceOffset;
} gdi_indexed_indirect_draw_info;

typedef struct {
    v3i GroupCount;
} gdi_indirect_dispatch_info;

Meta()
typedef enum {
    GDI_LOG_TYPE_INFO,
    GDI_LOG_TYPE_WARNING,
    GDI_LOG_TYPE_ERROR
} gdi_log_type;

#ifdef DEBUG_BUILD
typedef enum {
    GDI_OBJECT_TYPE_NONE,
    GDI_OBJECT_TYPE_TEXTURE,
    GDI_OBJECT_TYPE_TEXTURE_VIEW,
    GDI_OBJECT_TYPE_BUFFER,
    GDI_OBJECT_TYPE_SAMPLER,
    GDI_OBJECT_TYPE_BIND_GROUP_LAYOUT,
    GDI_OBJECT_TYPE_BIND_GROUP,
    GDI_OBJECT_TYPE_SHADER,
    GDI_OBJECT_TYPE_SWAPCHAIN
} gdi_object_type;
#endif

/* Structs */
#define GDI_Resource_Define(name) \
typedef struct { \
gdi_id ID; \
} name; \
function inline name _GDI_Null_##name() { \
name Result; \
Memory_Clear(&Result, sizeof(name)); \
return Result; \
} \
function inline name _GDI_Make_##name(u32 ID) { \
name Result = { .ID = { ID } }; \
return Result; \
} \
Array_Define(name)

GDI_Resource_Define(gdi_texture);
GDI_Resource_Define(gdi_texture_view);
GDI_Resource_Define(gdi_buffer);
GDI_Resource_Define(gdi_sampler);
GDI_Resource_Define(gdi_layout);
GDI_Resource_Define(gdi_bind_group);
GDI_Resource_Define(gdi_shader);
GDI_Resource_Define(gdi_swapchain);
GDI_Resource_Define(gdi_query_pool);

typedef union {
    gdi_id ID;
    struct {
        u16 	   Index;
        atomic_u16 Generation;
    };
} gdi_pool_id;

typedef struct {
    async_stack_index16 FreeIndices;
    gdi_pool_id* 		IDs;
} gdi_pool;

typedef struct {
    gdi_device_type Type;
    b32             IsAsyncComputeSupported;
    /* True when VkPhysicalDeviceLimits::timestampComputeAndGraphics: GPU timestamp queries on graphics and compute use the same time domain (required to compare them). */
    b32             GraphicsAndComputeTimestampsComparable;
    u32 			DeviceIndex;
    string 			DeviceName;
} gdi_device;
Array_Define(gdi_device);

typedef struct {
    gdi_format 		  Format;
    v2i 			  Dim;
    gdi_texture_usage Usage;
    u32 			  MipCount;
    const buffer* 	  InitialData;
    string 			  DebugName;
} gdi_texture_create_info;

typedef struct {
    gdi_format 		  Format;
    v2i 	   		  Dim;
    gdi_texture_usage Usage;
    u32 			  MipCount;
} gdi_texture_info;

typedef struct {
    gdi_texture Texture;
    u32 	   	  MipOffset;
    u32 	   	  MipCount;
    v2i 	   	  Offset;
    v2i 	   	  Dim;
    const buffer* UpdateData;
} gdi_texture_update;
Array_Define(gdi_texture_update);

typedef struct {
    gdi_texture Texture;
    gdi_format Format;
    u32 	   MipOffset;
    u32 	   MipCount;
    string 	   DebugName;
} gdi_texture_view_create_info;

typedef struct {
    size_t 			 Size;
    gdi_buffer_usage Usage;
    buffer			 InitialData;
    string 			 DebugName;
} gdi_buffer_create_info;

typedef struct {
    gdi_filter 		 Filter;
    gdi_address_mode AddressModeU;
    gdi_address_mode AddressModeV;
    string 			 DebugName;
} gdi_sampler_create_info;

typedef struct {
    gdi_bind_group_type Type;
    u32 				Count;
    gdi_sampler* 		StaticSamplers;
} gdi_bind_group_binding;

Array_Define(gdi_bind_group_binding);
typedef struct {
    gdi_bind_group_binding_array Bindings;
    string 			  			 DebugName;
} gdi_bind_group_layout_create_info;

typedef struct {
    gdi_buffer Buffer;
    size_t 	   Offset;
    size_t 	   Size;
} gdi_bind_group_buffer;
Array_Define(gdi_bind_group_buffer);

typedef struct {
    gdi_bind_group DstBindGroup;
    u32 	   DstBinding;
    u32 	   DstIndex;
    
    gdi_bind_group_buffer_array Buffers;
    gdi_texture_view_array TextureViews;
    gdi_sampler_array Samplers;
} gdi_bind_group_write;
Array_Define(gdi_bind_group_write);

typedef struct {
    gdi_bind_group_write_array Writes;
} gdi_bind_group_write_info;

typedef struct {
    gdi_bind_group DstBindGroup;
    u32 	   DstBinding;
    u32 	   DstIndex;
    gdi_bind_group SrcBindGroup;
    u32 	   SrcBinding;
    u32 	   SrcIndex;
    u32 	   Count;
} gdi_bind_group_copy;
Array_Define(gdi_bind_group_copy);

typedef struct {
    gdi_bind_group_copy_array Copies;
} gdi_bind_group_copy_info;

typedef struct {
    gdi_layout Layout;
    gdi_bind_group_write_array Writes;
    gdi_bind_group_copy_array  Copies;
    string 			 		   DebugName;
} gdi_bind_group_create_info;

typedef struct {
    string     Semantic;
    gdi_format Format;
} gdi_vtx_attribute;
Array_Define(gdi_vtx_attribute);

typedef struct {
    size_t Stride;
    gdi_vertex_input_rate InputRate;
    gdi_vtx_attribute_array Attributes;
} gdi_vtx_binding;
Array_Define(gdi_vtx_binding);

typedef struct {
    b32 			 TestEnabled;
    b32 			 WriteEnabled;
    gdi_compare_func CompareFunc;
    gdi_format DepthFormat;
} gdi_depth_state;

typedef struct {
    gdi_blend SrcFactor;
    gdi_blend DstFactor;
    b32 DisableColorWrite;
} gdi_blend_state;
Array_Define(gdi_blend_state);

typedef struct {
    buffer VS;
    buffer PS;
    buffer CS;
    gdi_layout_array BindGroupLayouts;
    gdi_bind_group_binding_array WritableBindings;
    u32 		   	 PushConstantCount;
    gdi_vtx_binding_array VtxBindings;
    gdi_format RenderTargetFormats[GDI_MAX_RENDER_TARGET_COUNT];
    gdi_blend_state_array BlendStates;
    gdi_depth_state DepthState;
    gdi_primitive Primitive;
    b32 		  IsWireframe;
    gdi_cull_mode CullMode;
    string 		  DebugName;
} gdi_shader_create_info;

#if defined(OS_OSX)
#ifdef __OBJC__
@class CAMetalLayer;
#else
typedef void CAMetalLayer;
#endif
#endif

#if defined(OS_WIN32)
#include <windows.h>
#endif

#if defined(OS_LINUX)
#undef function
#include <X11/Xlib.h>
#define function static
#undef Status
#endif

typedef struct {
#if defined(OS_WIN32)
    HWND 	  Window;
    HINSTANCE Instance;
#elif defined(OS_OSX)
    CAMetalLayer* Layer;
#elif defined(OS_LINUX)
    Display* Display;
    Window Window;
#endif
    gdi_format Format;
    string DebugName;
} gdi_swapchain_create_info;

typedef struct {
    gdi_format Format;
    v2i 	   Dim;
} gdi_swapchain_info;

typedef struct {
    u32    Count;
    string DebugName;
} gdi_query_pool_create_info;

typedef struct {
    u64 Ticks;
    b32 Available;
} gdi_timestamp_result;

typedef union {
    f32 F32[4];
    u32 U32[4];
    s32 S32[4];
} gdi_clear;

typedef struct {
    b32 ShouldClear;
    union {
        f32 F32[4];
        u32 U32[4];
        s32 S32[4];
    };
} gdi_clear_color;

typedef struct {
    b32 ShouldClear;
    f32 Depth;
} gdi_clear_depth;

typedef struct {
    gdi_texture_view RenderTargetViews[GDI_MAX_RENDER_TARGET_COUNT];
    gdi_texture_view DepthBufferView;
    gdi_clear_color ClearColors[GDI_MAX_RENDER_TARGET_COUNT];
    gdi_clear_depth ClearDepth;
    b32 UseViewport;
    s32 ViewportX;
    s32 ViewportY;
    s32 ViewportW;
    s32 ViewportH;
} gdi_render_pass_begin_info;

#define GDI_MAX_PUSH_CONSTANT_COUNT 32
#define GDI_MAX_PUSH_CONSTANT_SIZE (GDI_MAX_PUSH_CONSTANT_COUNT * sizeof(u32))

typedef struct {
    gdi_shader Shader;
    gdi_bind_group BindGroups[GDI_MAX_BIND_GROUP_COUNT-1]; //Save one slot for the writable bind group
    u32 	   PushConstantCount;
    u32 	   PushConstants[GDI_MAX_PUSH_CONSTANT_COUNT];
    v3i 	   ThreadGroupCount;
    /* If non-null, backend issues vkCmdDispatchIndirect instead of vkCmdDispatch (offset is in bytes). */
    gdi_buffer IndirectBuffer;
    u64        IndirectOffset;
} gdi_dispatch;
Array_Define(gdi_dispatch);

typedef struct {
    gdi_shader Shader;
    gdi_bind_group BindGroups[GDI_MAX_BIND_GROUP_COUNT];
    u32 		   DynamicOffsets[GDI_MAX_BIND_GROUP_COUNT];
    gdi_buffer VtxBuffers[GDI_MAX_VTX_BUFFER_COUNT];
    gdi_buffer IdxBuffer;
    gdi_idx_format IdxFormat;
    s32 		   ScissorMinX;
    s32 		   ScissorMinY;
    s32 		   ScissorMaxX;
    s32 		   ScissorMaxY;
    gdi_draw_type  DrawType;
    /* Meaning depends on DrawType — see below. */
    u32 		   PrimitiveCount;
    u32 		   PrimitiveOffset;
    u32 		   VtxOffset;
    u32 		   InstanceCount;
    u32 		   FirstInstance;
    gdi_buffer     IndirectBuffer;
    gdi_buffer     IndirectCountBuffer;
    u32 		   PushConstantCount;
    u32 		   PushConstants[GDI_MAX_PUSH_CONSTANT_COUNT];
} gdi_draw_state;

/*
  gdi_draw_state field semantics by draw type:

  GDI_DRAW_TYPE_IDX / VTX (direct):
    PrimitiveCount = index or vertex count; PrimitiveOffset = first index or first vertex (u32 values stored in u64);
    VtxOffset = base vertex for indexed draws; InstanceCount / FirstInstance = instancing.

  GDI_DRAW_TYPE_*_INDIRECT (fixed drawCount):
    IndirectBuffer = argument buffer; PrimitiveOffset = byte offset into IndirectBuffer;
    PrimitiveCount = drawCount; VtxOffset = stride (0 = default: sizeof(gdi_indirect_draw_info) for non-indexed, sizeof(gdi_indexed_indirect_draw_info) for indexed).

  GDI_DRAW_TYPE_*_INDIRECT_COUNT:
    IndirectBuffer = argument buffer; IndirectCountBuffer = count buffer;
    PrimitiveOffset = byte offset into IndirectBuffer; FirstInstance = byte offset into IndirectCountBuffer;
    PrimitiveCount = maxDrawCount; VtxOffset = stride (0 = default).
*/

enum {
    GDI_RENDER_PASS_SHADER_BIT = (1 << 0),
    GDI_RENDER_PASS_BIND_GROUP_BIT = (1 << 1),
    GDI_RENDER_PASS_VTX_BUFFER_BIT = (1 << 5),
    GDI_RENDER_PASS_IDX_BUFFER_BIT = (1 << 9),
    GDI_RENDER_PASS_IDX_FORMAT_BIT = (1 << 10),
    GDI_RENDER_PASS_SCISSOR_MIN_X_BIT = (1 << 11),
    GDI_RENDER_PASS_SCISSOR_MIN_Y_BIT = (1 << 12),
    GDI_RENDER_PASS_SCISSOR_MAX_X_BIT = (1 << 13),
    GDI_RENDER_PASS_SCISSOR_MAX_Y_BIT = (1 << 14),
    GDI_RENDER_PASS_DRAW_TYPE_BIT = (1 << 15),
    GDI_RENDER_PASS_PRIMITIVE_COUNT_BIT = (1 << 16),
    GDI_RENDER_PASS_PRIMITIVE_OFFSET_BIT = (1 << 17),
    GDI_RENDER_PASS_VTX_OFFSET_BIT = (1 << 18),
    GDI_RENDER_PASS_INSTANCE_COUNT_BIT = (1 << 19),
    GDI_RENDER_PASS_FIRST_INSTANCE_BIT = (1 << 20),
    GDI_RENDER_PASS_INDIRECT_BUFFER_BIT = (1 << 21),
    GDI_RENDER_PASS_INDIRECT_COUNT_BUFFER_BIT = (1 << 22),
    GDI_RENDER_PASS_PUSH_CONSTANT_COUNT = (1 << 23),
};
#define GDI_RENDER_PASS_SCISSOR (GDI_RENDER_PASS_SCISSOR_MIN_X_BIT|GDI_RENDER_PASS_SCISSOR_MIN_Y_BIT|GDI_RENDER_PASS_SCISSOR_MAX_X_BIT|GDI_RENDER_PASS_SCISSOR_MAX_Y_BIT)

typedef struct {
    gdi_draw_state PrevState;
    gdi_draw_state CurrentState;
    memory_reserve Memory;
    size_t 		   Offset;
} gdi_render_pass;

typedef enum {
    GDI_SIGNAL_TYPE_GRAPHICS,
    GDI_SIGNAL_TYPE_ASYNC_COMPUTE
} gdi_signal_type;

typedef struct {
    gdi_signal_type Type;
    u64             Value;
} gdi_signal;

typedef enum {
    GDI_PASS_TYPE_RENDER,
    GDI_PASS_TYPE_COMPUTE,
    GDI_PASS_TYPE_ASYNC_COMPUTE,
    GDI_PASS_TYPE_WAIT,
    GDI_PASS_TYPE_TIMESTAMP
} gdi_pass_type;

typedef struct {
    gdi_texture_view_array TextureWrites;
    gdi_buffer_array BufferWrites;
    gdi_dispatch_array Dispatches;
} gdi_compute_pass;

typedef struct gdi_pass gdi_pass;
struct gdi_pass {
    gdi_pass_type Type;
    union {
        gdi_render_pass* RenderPass;
        gdi_compute_pass ComputePass;
        gdi_signal       Wait;
        struct {
            gdi_query_pool Pool;
            u32            Index;
            b32            Async; /* true: compute queue (GDI_Write_Timestamp_Async); false: graphics */
        } Timestamp;
    };
    u64 SignalValue;
    gdi_pass* Next;
};

#define GDI_TEXTURE_READBACK_DEFINE(name) void name(gdi_texture Texture, v2i Dim, gdi_format Format, const void* Texels, u64 UserData)
typedef GDI_TEXTURE_READBACK_DEFINE(gdi_texture_readback_func);
typedef struct {
    gdi_texture Texture;
    u64 					   UserData;
    gdi_texture_readback_func* ReadbackFunc;
} gdi_texture_readback;

#define GDI_BUFFER_READBACK_DEFINE(name) void name(gdi_buffer Buffer, size_t Size, const void* Data, u64 UserData)
typedef GDI_BUFFER_READBACK_DEFINE(gdi_buffer_readback_func);
typedef struct {
    gdi_buffer Buffer;
    u64 					  UserData;
    gdi_buffer_readback_func* ReadbackFunc;
} gdi_buffer_readback;

function inline u64 GDI_Readback_User_Data(const void* Ptr) {
    return (u64)(uintptr_t)Ptr;
}
function inline void* GDI_Readback_User_Ptr(u64 UserData) {
    return (void*)(uintptr_t)UserData;
}

Array_Define(gdi_texture_readback);
Array_Define(gdi_buffer_readback);
typedef struct {
    gdi_texture_readback_array TextureReadbacks;
    gdi_buffer_readback_array  BufferReadbacks;
    gdi_swapchain_array 		   Swapchains;
} gdi_render_params;

#define GDI_LOG_DEFINE(name) void name(gdi_log_type Type, string Message, void* UserData)
typedef GDI_LOG_DEFINE(gdi_log_func);

typedef struct {
    gdi_log_func* LogFunc;
    void* 		  UserData;
} gdi_log_callbacks;

typedef struct {
    base* 			  Base;
    gdi_log_callbacks LogCallbacks;
    u32 			  FramesInFlight;
} gdi_init_info;

typedef struct gdi gdi;
typedef struct {
    gdi* GDI;
    gdi_device* Device;
    arena* FrameArena;
    
    size_t ConstantBufferAlignment;
    f64    TimestampPeriod;
    b32    HasDrawIndirectCount;
    
    os_tls*    IMThreadLocalStorage;
    atomic_ptr TopIM;
    
    gdi_pass* FirstPass;
    gdi_pass* LastPass;
    
    u64 NextGraphicsSignalValue;
    u64 NextComputeSignalValue;
} gdi_device_context;

#define GDI_BACKEND_SET_DEVICE_CONTEXT_DEFINE(name) b32 name(gdi* GDI, gdi_device* Device)

#define GDI_BACKEND_CREATE_TEXTURE_DEFINE(name) gdi_texture name(gdi* GDI, const gdi_texture_create_info* TextureInfo)
#define GDI_BACKEND_DELETE_TEXTURE_DEFINE(name) void name(gdi* GDI, gdi_texture TextureHandle)
#define GDI_BACKEND_UPDATE_TEXTURES_DEFINE(name) void name(gdi* GDI, gdi_texture_update_array Updates)
#define GDI_BACKEND_GET_TEXTURE_INFO_DEFINE(name) gdi_texture_info name(gdi* GDI, gdi_texture Texture)

#define GDI_BACKEND_CREATE_TEXTURE_VIEW_DEFINE(name) gdi_texture_view name(gdi* GDI, const gdi_texture_view_create_info* TextureViewInfo)
#define GDI_BACKEND_DELETE_TEXTURE_VIEW_DEFINE(name) void name(gdi* GDI, gdi_texture_view TextureViewHandle)
#define GDI_BACKEND_GET_TEXTURE_VIEW_TEXTURE_DEFINE(name) gdi_texture name(gdi* GDI, gdi_texture_view TextureViewHandle)

#define GDI_BACKEND_CREATE_BUFFER_DEFINE(name) gdi_buffer name(gdi* GDI, const gdi_buffer_create_info* BufferInfo)
#define GDI_BACKEND_DELETE_BUFFER_DEFINE(name) void name(gdi* GDI, gdi_buffer BufferHandle)
#define GDI_BACKEND_MAP_BUFFER_DEFINE(name) void* name(gdi* GDI, gdi_buffer BufferHandle, size_t Offset, size_t Size)
#define GDI_BACKEND_UNMAP_BUFFER_DEFINE(name) void name(gdi* GDI, gdi_buffer BufferHandle)

#define GDI_BACKEND_CREATE_SAMPLER_DEFINE(name) gdi_sampler name(gdi* GDI, const gdi_sampler_create_info* SamplerInfo)
#define GDI_BACKEND_DELETE_SAMPLER_DEFINE(name) void name(gdi* GDI, gdi_sampler SamplerHandle)

#define GDI_BACKEND_CREATE_BIND_GROUP_LAYOUT_DEFINE(name) gdi_layout name(gdi* GDI, const gdi_bind_group_layout_create_info* BindGroupLayoutInfo)
#define GDI_BACKEND_DELETE_BIND_GROUP_LAYOUT_DEFINE(name) void name(gdi* GDI, gdi_layout BindGroupLayoutHandle)

#define GDI_BACKEND_CREATE_BIND_GROUP_DEFINE(name) gdi_bind_group name(gdi* GDI, const gdi_bind_group_create_info* BindGroupInfo)
#define GDI_BACKEND_DELETE_BIND_GROUP_DEFINE(name) void name(gdi* GDI, gdi_bind_group BindGroupHandle)
#define GDI_BACKEND_UPDATE_BIND_GROUPS_DEFINE(name) void name(gdi* GDI, gdi_bind_group_write_array Writes, gdi_bind_group_copy_array Copies)

#define GDI_BACKEND_CREATE_SHADER_DEFINE(name) gdi_shader name(gdi* GDI, const gdi_shader_create_info* ShaderInfo)
#define GDI_BACKEND_DELETE_SHADER_DEFINE(name) void name(gdi* GDI, gdi_shader ShaderHandle)

#define GDI_BACKEND_CREATE_SWAPCHAIN_DEFINE(name) gdi_swapchain name(gdi* GDI, const gdi_swapchain_create_info* SwapchainInfo)
#define GDI_BACKEND_DELETE_SWAPCHAIN_DEFINE(name) void name(gdi* GDI, gdi_swapchain SwapchainHandle)
#define GDI_BACKEND_GET_SWAPCHAIN_VIEW_DEFINE(name) gdi_texture_view name(gdi* GDI, gdi_swapchain SwapchainHandle)
#define GDI_BACKEND_RESIZE_SWAPCHAIN_DEFINE(name) void name(gdi* GDI, gdi_swapchain SwapchainHandle)
#define GDI_BACKEND_GET_SWAPCHAIN_INFO_DEFINE(name) gdi_swapchain_info name(gdi* GDI, gdi_swapchain SwapchainHandle)

#define GDI_BACKEND_CREATE_QUERY_POOL_DEFINE(name) gdi_query_pool name(gdi* GDI, const gdi_query_pool_create_info* QueryPoolInfo)
#define GDI_BACKEND_DELETE_QUERY_POOL_DEFINE(name) void name(gdi* GDI, gdi_query_pool QueryPoolHandle)
#define GDI_BACKEND_GET_QUERY_RESULTS_DEFINE(name) b32 name(gdi* GDI, gdi_query_pool QueryPool, u32 FirstQuery, u32 QueryCount, gdi_timestamp_result* Results)

#define GDI_BACKEND_BEGIN_RENDER_PASS_DEFINE(name) gdi_render_pass* name(gdi* GDI, const gdi_render_pass_begin_info* BeginInfo)
#define GDI_BACKEND_END_RENDER_PASS_DEFINE(name) void name(gdi* GDI, gdi_render_pass* RenderPass)

#define GDI_BACKEND_RENDER_DEFINE(name) void name(gdi* GDI, const gdi_render_params* RenderParams)

#define GDI_BACKEND_SHUTDOWN_DEFINE(name) void name(gdi* GDI, gdi_shutdown_flags Flags)

#define GDI_BACKEND_FLUSH_DEFINE(name) void name(gdi* GDI)

typedef GDI_BACKEND_SET_DEVICE_CONTEXT_DEFINE(gdi_backend_set_device_context_func);

typedef GDI_BACKEND_CREATE_TEXTURE_DEFINE(gdi_backend_create_texture_func);
typedef GDI_BACKEND_DELETE_TEXTURE_DEFINE(gdi_backend_delete_texture_func);
typedef GDI_BACKEND_UPDATE_TEXTURES_DEFINE(gdi_backend_update_textures_func);
typedef GDI_BACKEND_GET_TEXTURE_INFO_DEFINE(gdi_backend_get_texture_info_func);

typedef GDI_BACKEND_CREATE_TEXTURE_VIEW_DEFINE(gdi_backend_create_texture_view_func);
typedef GDI_BACKEND_DELETE_TEXTURE_VIEW_DEFINE(gdi_backend_delete_texture_view_func);
typedef GDI_BACKEND_GET_TEXTURE_VIEW_TEXTURE_DEFINE(gdi_backend_get_texture_view_texture_func);

typedef GDI_BACKEND_CREATE_BUFFER_DEFINE(gdi_backend_create_buffer_func);
typedef GDI_BACKEND_DELETE_BUFFER_DEFINE(gdi_backend_delete_buffer_func);
typedef GDI_BACKEND_MAP_BUFFER_DEFINE(gdi_backend_map_buffer_func);
typedef GDI_BACKEND_UNMAP_BUFFER_DEFINE(gdi_backend_unmap_buffer_func);

typedef GDI_BACKEND_CREATE_SAMPLER_DEFINE(gdi_backend_create_sampler_func);
typedef GDI_BACKEND_DELETE_SAMPLER_DEFINE(gdi_backend_delete_sampler_func);

typedef GDI_BACKEND_CREATE_BIND_GROUP_LAYOUT_DEFINE(gdi_backend_create_bind_group_layout_func);
typedef GDI_BACKEND_DELETE_BIND_GROUP_LAYOUT_DEFINE(gdi_backend_delete_bind_group_layout_func);

typedef GDI_BACKEND_CREATE_BIND_GROUP_DEFINE(gdi_backend_create_bind_group_func);
typedef GDI_BACKEND_DELETE_BIND_GROUP_DEFINE(gdi_backend_delete_bind_group_func);
typedef GDI_BACKEND_UPDATE_BIND_GROUPS_DEFINE(gdi_backend_update_bind_groups_func);

typedef GDI_BACKEND_CREATE_SHADER_DEFINE(gdi_backend_create_shader_func);
typedef GDI_BACKEND_DELETE_SHADER_DEFINE(gdi_backend_delete_shader_func);

typedef GDI_BACKEND_CREATE_SWAPCHAIN_DEFINE(gdi_backend_create_swapchain_func);
typedef GDI_BACKEND_DELETE_SWAPCHAIN_DEFINE(gdi_backend_delete_swapchain_func);
typedef GDI_BACKEND_GET_SWAPCHAIN_VIEW_DEFINE(gdi_backend_get_swapchain_view_func);
typedef GDI_BACKEND_RESIZE_SWAPCHAIN_DEFINE(gdi_backend_resize_swapchain_func);
typedef GDI_BACKEND_GET_SWAPCHAIN_INFO_DEFINE(gdi_backend_get_swapchain_info_func);

typedef GDI_BACKEND_CREATE_QUERY_POOL_DEFINE(gdi_backend_create_query_pool_func);
typedef GDI_BACKEND_DELETE_QUERY_POOL_DEFINE(gdi_backend_delete_query_pool_func);
typedef GDI_BACKEND_GET_QUERY_RESULTS_DEFINE(gdi_backend_get_query_results_func);

typedef GDI_BACKEND_BEGIN_RENDER_PASS_DEFINE(gdi_backend_begin_render_pass_func);
typedef GDI_BACKEND_END_RENDER_PASS_DEFINE(gdi_backend_end_render_pass_func);

typedef GDI_BACKEND_RENDER_DEFINE(gdi_backend_render_func);

typedef GDI_BACKEND_SHUTDOWN_DEFINE(gdi_backend_shutdown_func);

typedef GDI_BACKEND_FLUSH_DEFINE(gdi_backend_flush_func);

typedef struct {
    gdi_backend_set_device_context_func* SetDeviceContextFunc;
    
    gdi_backend_create_texture_func* CreateTextureFunc;
    gdi_backend_delete_texture_func* DeleteTextureFunc;
    gdi_backend_update_textures_func* UpdateTexturesFunc;
    gdi_backend_get_texture_info_func* GetTextureInfoFunc;
    
    gdi_backend_create_texture_view_func* CreateTextureViewFunc;
    gdi_backend_delete_texture_view_func* DeleteTextureViewFunc;
    gdi_backend_get_texture_view_texture_func* GetTextureViewTextureFunc;
    
    gdi_backend_create_buffer_func* CreateBufferFunc;
    gdi_backend_delete_buffer_func* DeleteBufferFunc;
    gdi_backend_map_buffer_func* MapBufferFunc;
    gdi_backend_unmap_buffer_func* UnmapBufferFunc;
    
    gdi_backend_create_sampler_func* CreateSamplerFunc;
    gdi_backend_delete_sampler_func* DeleteSamplerFunc;
    
    gdi_backend_create_bind_group_layout_func* CreateBindGroupLayoutFunc;
    gdi_backend_delete_bind_group_layout_func* DeleteBindGroupLayoutFunc;
    
    gdi_backend_create_bind_group_func*  CreateBindGroupFunc;
    gdi_backend_delete_bind_group_func*  DeleteBindGroupFunc;
    gdi_backend_update_bind_groups_func* UpdateBindGroupsFunc;
    
    gdi_backend_create_shader_func* CreateShaderFunc;
    gdi_backend_delete_shader_func* DeleteShaderFunc;
    
    gdi_backend_create_swapchain_func*   CreateSwapchainFunc;
    gdi_backend_delete_swapchain_func*   DeleteSwapchainFunc;
    gdi_backend_get_swapchain_view_func* GetSwapchainViewFunc;
    gdi_backend_resize_swapchain_func*   ResizeSwapchainFunc;
    gdi_backend_get_swapchain_info_func* GetSwapchainInfoFunc;
    
    gdi_backend_create_query_pool_func*    CreateQueryPoolFunc;
    gdi_backend_delete_query_pool_func*    DeleteQueryPoolFunc;
    gdi_backend_get_query_results_func*    GetQueryResultsFunc;

    gdi_backend_begin_render_pass_func* BeginRenderPassFunc;
    gdi_backend_end_render_pass_func* EndRenderPassFunc;
    
    gdi_backend_render_func* RenderFunc;
    gdi_backend_shutdown_func* ShutdownFunc;
    gdi_backend_flush_func* FlushFunc;
} gdi_backend_vtable;

struct gdi {
    gdi_backend_vtable*   Backend;
    arena* 				  Arena;
    u32 				  FramesInFlight;
    gdi_device_array 	  Devices;
    gdi_device_context*   DeviceContext;
};

#define GDI_Backend_Set_Device_Context(device) GDI_Get()->Backend->SetDeviceContextFunc(GDI_Get(), device)

#define GDI_Backend_Create_Texture(info) GDI_Get()->Backend->CreateTextureFunc(GDI_Get(), info)
#define GDI_Backend_Delete_Texture(texture) GDI_Get()->Backend->DeleteTextureFunc(GDI_Get(), texture)
#define GDI_Backend_Update_Textures(updates) GDI_Get()->Backend->UpdateTexturesFunc(GDI_Get(), updates)
#define GDI_Backend_Get_Texture_Info(texture) GDI_Get()->Backend->GetTextureInfoFunc(GDI_Get(), texture)

#define GDI_Backend_Create_Texture_View(info) GDI_Get()->Backend->CreateTextureViewFunc(GDI_Get(), info)
#define GDI_Backend_Delete_Texture_View(texture_view) GDI_Get()->Backend->DeleteTextureViewFunc(GDI_Get(), texture_view)
#define GDI_Backend_Get_Texture_View_Texture(texture_view) GDI_Get()->Backend->GetTextureViewTextureFunc(GDI_Get(), texture_view)

#define GDI_Backend_Create_Buffer(info) GDI_Get()->Backend->CreateBufferFunc(GDI_Get(), info)
#define GDI_Backend_Delete_Buffer(buffer) GDI_Get()->Backend->DeleteBufferFunc(GDI_Get(), buffer)
#define GDI_Backend_Map_Buffer(buffer, offset, size) GDI_Get()->Backend->MapBufferFunc(GDI_Get(), buffer, offset, size)
#define GDI_Backend_Unmap_Buffer(buffer) GDI_Get()->Backend->UnmapBufferFunc(GDI_Get(), buffer)

#define GDI_Backend_Create_Sampler(info) GDI_Get()->Backend->CreateSamplerFunc(GDI_Get(), info)
#define GDI_Backend_Delete_Sampler(sampler) GDI_Get()->Backend->DeleteSamplerFunc(GDI_Get(), sampler)

#define GDI_Backend_Create_Bind_Group_Layout(info) GDI_Get()->Backend->CreateBindGroupLayoutFunc(GDI_Get(), info)
#define GDI_Backend_Delete_Bind_Group_Layout(layout) GDI_Get()->Backend->DeleteBindGroupLayoutFunc(GDI_Get(), layout)

#define GDI_Backend_Create_Bind_Group(info) GDI_Get()->Backend->CreateBindGroupFunc(GDI_Get(), info)
#define GDI_Backend_Delete_Bind_Group(bind_group) GDI_Get()->Backend->DeleteBindGroupFunc(GDI_Get(), bind_group)
#define GDI_Backend_Update_Bind_Groups(writes, copies) GDI_Get()->Backend->UpdateBindGroupsFunc(GDI_Get(), writes, copies)

#define GDI_Backend_Create_Shader(info) GDI_Get()->Backend->CreateShaderFunc(GDI_Get(), info)
#define GDI_Backend_Delete_Shader(shader) GDI_Get()->Backend->DeleteShaderFunc(GDI_Get(), shader)

#define GDI_Backend_Create_Swapchain(info) GDI_Get()->Backend->CreateSwapchainFunc(GDI_Get(), info)
#define GDI_Backend_Delete_Swapchain(swapchain) GDI_Get()->Backend->DeleteSwapchainFunc(GDI_Get(), swapchain)
#define GDI_Backend_Get_Swapchain_View(swapchain) GDI_Get()->Backend->GetSwapchainViewFunc(GDI_Get(), swapchain)
#define GDI_Backend_Resize_Swapchain(swapchain) GDI_Get()->Backend->ResizeSwapchainFunc(GDI_Get(), swapchain)
#define GDI_Backend_Get_Swapchain_Info(swapchain) GDI_Get()->Backend->GetSwapchainInfoFunc(GDI_Get(), swapchain)

#define GDI_Backend_Create_Query_Pool(info) GDI_Get()->Backend->CreateQueryPoolFunc(GDI_Get(), info)
#define GDI_Backend_Delete_Query_Pool(pool) GDI_Get()->Backend->DeleteQueryPoolFunc(GDI_Get(), pool)
#define GDI_Backend_Get_Query_Results(pool, first, count, results) GDI_Get()->Backend->GetQueryResultsFunc(GDI_Get(), pool, first, count, results)

#define GDI_Backend_Begin_Render_Pass(begin_info) GDI_Get()->Backend->BeginRenderPassFunc(GDI_Get(), begin_info)
#define GDI_Backend_End_Render_Pass(render_pass) GDI_Get()->Backend->EndRenderPassFunc(GDI_Get(), render_pass)

#define GDI_Backend_Render(render_params) GDI_Get()->Backend->RenderFunc(GDI_Get(), render_params)

#define GDI_Shutdown(flags) GDI_Get()->Backend->ShutdownFunc(GDI_Get(), flags)
#define GDI_Backend_Flush() GDI_Get()->Backend->FlushFunc(GDI_Get())

#define GDI_Get_Devices() GDI_Get()->Devices
#define GDI_Constant_Buffer_Alignment() GDI_Get()->DeviceContext->ConstantBufferAlignment
#define GDI_Get_Timestamp_Period() GDI_Get()->DeviceContext->TimestampPeriod
#define GDI_Get_Swapchain_Dim(swapchain) GDI_Get_Swapchain_Info(swapchain).Dim
#define GDI_Is_Async_Compute_Supported() GDI_Get_Device_Context()->Device->IsAsyncComputeSupported
#define GDI_Are_Graphics_And_Compute_Timestamps_Comparable() GDI_Get_Device_Context()->Device->GraphicsAndComputeTimestampsComparable

/* Others */

#define GDI_INIT_DEFINE(name) gdi* name(const gdi_init_info* InitInfo)
export_function GDI_INIT_DEFINE(GDI_Init);

/*Quick access helper lookups*/
function inline gdi_id GDI_Null_ID() {
    gdi_id Result = { 0 };
    return Result;
}

function inline b32 GDI_ID_Is_Null(gdi_id ID) {
    return ID.ID == 0;
}

#define GDI_Is_Null(handle) GDI_ID_Is_Null(handle.ID)
#define GDI_Is_Equal(a, b) ((a).ID.ID == (b).ID.ID)
#define GDI_Null_Handle(type) _GDI_Null_##type()
#define GDI_Make_Handle(type, id) _GDI_Make_##type(id)

export_function gdi_format 			GDI_Get_SRGB_Format(gdi_format Format);
export_function size_t 	   			GDI_Get_Format_Size(gdi_format);
export_function gdi* 	   			GDI_Get();
export_function void 	   			GDI_Set(gdi* GDI);
export_function b32 	   			GDI_Set_Device_Context(gdi_device* Device);
export_function b32        			GDI_Set_Default_Device_Context();
export_function gdi_device_context* GDI_Get_Device_Context();

export_function gdi_texture GDI_Create_Texture(const gdi_texture_create_info* CreateInfo);
export_function void GDI_Delete_Texture(gdi_texture Texture);
export_function void GDI_Update_Textures(gdi_texture_update_array Updates);
export_function gdi_texture_info GDI_Get_Texture_Info(gdi_texture Texture);
export_function gdi_texture_view GDI_Create_Texture_View(const gdi_texture_view_create_info* CreateInfo);
export_function gdi_texture_view GDI_Create_Texture_View_From_Texture(gdi_texture Texture);
export_function void GDI_Delete_Texture_View(gdi_texture_view TextureView);
export_function gdi_texture GDI_Get_Texture_View_Texture(gdi_texture_view TextureView);
export_function gdi_buffer GDI_Create_Buffer(const gdi_buffer_create_info* CreateInfo);
export_function void GDI_Delete_Buffer(gdi_buffer Buffer);
export_function void* GDI_Map_Buffer(gdi_buffer Buffer, size_t Offset, size_t Size);
export_function void GDI_Unmap_Buffer(gdi_buffer Buffer);
export_function gdi_sampler GDI_Create_Sampler(const gdi_sampler_create_info* CreateInfo);
export_function void GDI_Delete_Sampler(gdi_sampler Sampler);
export_function gdi_layout GDI_Create_Bind_Group_Layout(const gdi_bind_group_layout_create_info* CreateInfo);
export_function void GDI_Delete_Bind_Group_Layout(gdi_layout BindGroupLayout);
export_function gdi_bind_group GDI_Create_Bind_Group(const gdi_bind_group_create_info* CreateInfo);
export_function void GDI_Delete_Bind_Group(gdi_bind_group BindGroup);
export_function void GDI_Update_Bind_Groups(gdi_bind_group_write_array Writes, gdi_bind_group_copy_array Copies);
export_function gdi_shader GDI_Create_Shader(const gdi_shader_create_info* CreateInfo);
export_function void GDI_Delete_Shader(gdi_shader Shader);
export_function gdi_swapchain GDI_Create_Swapchain(const gdi_swapchain_create_info* CreateInfo);
export_function void GDI_Delete_Swapchain(gdi_swapchain Swapchain);
export_function gdi_texture_view GDI_Get_Swapchain_View(gdi_swapchain Swapchain);
export_function void GDI_Resize_Swapchain(gdi_swapchain Swapchain);
export_function gdi_swapchain_info GDI_Get_Swapchain_Info(gdi_swapchain Swapchain);
export_function gdi_query_pool GDI_Create_Query_Pool(const gdi_query_pool_create_info* CreateInfo);
export_function void GDI_Delete_Query_Pool(gdi_query_pool QueryPool);
export_function void GDI_Write_Timestamp(gdi_query_pool Pool, u32 Index);
export_function void GDI_Write_Timestamp_Async(gdi_query_pool Pool, u32 Index);
export_function b32 GDI_Get_Query_Results(gdi_query_pool Pool, u32 FirstQuery, u32 QueryCount, gdi_timestamp_result* Results);
export_function void GDI_Flush(void);

/* Frames */
export_function gdi_signal GDI_Submit_Render_Pass(gdi_render_pass* RenderPass);
export_function gdi_signal GDI_Submit_Compute_Pass(gdi_texture_view_array TextureWrites, gdi_buffer_array BufferWrites, gdi_dispatch_array Dispatches);
export_function gdi_signal GDI_Submit_Async_Compute_Pass(gdi_texture_view_array TextureWrites, gdi_buffer_array BufferWrites, gdi_dispatch_array Dispatches);
export_function void GDI_Wait_Signal(gdi_signal Signal);
export_function void GDI_Render(const gdi_render_params* RenderParams);

/* Render Pass */
export_function gdi_render_pass* GDI_Begin_Render_Pass(const gdi_render_pass_begin_info* BeginInfo);
export_function void GDI_End_Render_Pass(gdi_render_pass* RenderPass);

export_function gdi_shader Render_Get_Shader(gdi_render_pass* RenderPass);

export_function void Render_Set_Shader(gdi_render_pass* RenderPass, gdi_shader Shader);
export_function void Render_Set_Bind_Groups(gdi_render_pass* RenderPass, size_t Offset, gdi_bind_group* BindGroups, size_t Count);
export_function void Render_Set_Bind_Group(gdi_render_pass* RenderPass, size_t Index, gdi_bind_group BindGroup);
export_function void Render_Set_Push_Constants(gdi_render_pass* RenderPass, void* Data, size_t Size);
export_function void Render_Set_Vtx_Buffer(gdi_render_pass* RenderPass, u32 Index, gdi_buffer VtxBuffer);
export_function void Render_Set_Vtx_Buffers(gdi_render_pass* RenderPass, u32 Count, gdi_buffer* VtxBuffers);
export_function void Render_Set_Idx_Buffer(gdi_render_pass* RenderPass, gdi_buffer IdxBuffer, gdi_idx_format IdxFormat);
export_function void Render_Set_Scissor(gdi_render_pass* RenderPass, s32 MinX, s32 MinY, s32 MaxX, s32 MaxY);
export_function void Render_Draw_Idx(gdi_render_pass* RenderPass, u32 IdxCount, u32 IdxOffset, u32 VtxOffset);
export_function void Render_Draw_Idx_Instanced(gdi_render_pass* RenderPass, u32 IdxCount, u32 IdxOffset, u32 VtxOffset, u32 InstanceCount, u32 FirstInstance);
export_function void Render_Draw(gdi_render_pass* RenderPass, u32 VtxCount, u32 VtxOffset);
export_function void Render_Draw_Instanced(gdi_render_pass* RenderPass, u32 VtxCount, u32 VtxOffset, u32 InstanceCount, u32 FirstInstance);
export_function void Render_Draw_Indirect(gdi_render_pass* RenderPass, gdi_buffer IndirectBuffer, u64 IndirectOffset, u32 DrawCount, u32 Stride);
export_function void Render_Draw_Idx_Indirect(gdi_render_pass* RenderPass, gdi_buffer IndirectBuffer, u64 IndirectOffset, u32 DrawCount, u32 Stride);
export_function void Render_Draw_Indirect_Count(gdi_render_pass* RenderPass, gdi_buffer IndirectBuffer, u64 IndirectOffset, gdi_buffer CountBuffer, u64 CountBufferOffset, u32 MaxDrawCount, u32 Stride);
export_function void Render_Draw_Idx_Indirect_Count(gdi_render_pass* RenderPass, gdi_buffer IndirectBuffer, u64 IndirectOffset, gdi_buffer CountBuffer, u64 CountBufferOffset, u32 MaxDrawCount, u32 Stride);

#include "im_gdi.h"

#endif