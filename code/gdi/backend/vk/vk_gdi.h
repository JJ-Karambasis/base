#ifndef VK_GDI_H
#define VK_GDI_H

#define VK_COLOR_COMPONENT_ALL (VK_COLOR_COMPONENT_R_BIT|VK_COLOR_COMPONENT_G_BIT|VK_COLOR_COMPONENT_B_BIT|VK_COLOR_COMPONENT_A_BIT)

typedef struct vk_gdi vk_gdi;
typedef struct vk_device_context vk_device_context;
typedef struct vk_frame_context vk_frame_context;
typedef struct vk_frame_thread_context vk_frame_thread_context;

#define MINIMUM_VK_CPU_BLOCK_SIZE MB(1)
typedef struct vk_cpu_buffer_block vk_cpu_buffer_block; 

typedef enum {
	VK_CPU_BUFFER_TYPE_UPLOAD,
	VK_CPU_BUFFER_TYPE_READBACK
} vk_cpu_buffer_type;

struct vk_cpu_buffer_block {
	VkBuffer 	  		 Buffer;
	VmaAllocation 		 Allocation;
	u8* 		  		 Start;
	u8* 		  		 Current;
	u8* 		  		 End;
	vk_cpu_buffer_block* Next;
};

typedef struct {
	arena* 		   		 BlockArena;
	vk_device_context* 	 Context;
	vk_cpu_buffer_type   Type;
	vk_cpu_buffer_block* FirstBlock;
	vk_cpu_buffer_block* LastBlock;
	vk_cpu_buffer_block* CurrentBlock;
} vk_cpu_buffer;

typedef struct {
	VkBuffer 	 Buffer;
	VkDeviceSize Offset;
	u8* 		 Ptr;
} vk_cpu_buffer_push;

typedef struct vk_bind_group_dynamic_descriptor vk_bind_group_dynamic_descriptor;
struct vk_bind_group_dynamic_descriptor {
	gdi_buffer Buffer;
	u32 		 Index;
	VkDeviceSize Offset;
	VkDeviceSize Size;
	vk_bind_group_dynamic_descriptor* Next;
};

typedef struct vk_bind_group_write_cmd vk_bind_group_write_cmd;
struct vk_bind_group_write_cmd {
	gdi_bind_group BindGroup;
	u32 							  Binding;
	size_t 							  LastUpdatedFrame;
	vk_bind_group_dynamic_descriptor* FirstDynamicDescriptor;
	vk_bind_group_dynamic_descriptor* LastDynamicDescriptor;
	vk_bind_group_write_cmd* Next;
};

typedef struct vk_bind_group_copy_cmd vk_bind_group_copy_cmd;
struct vk_bind_group_copy_cmd {
	gdi_bind_group DstBindGroup;
	u32        DstBinding;
	u32 	   DstIndex;
	gdi_bind_group SrcBindGroup;
	u32 	   SrcBinding;
	u32 	   SrcIndex;
	size_t 	   LastUpdatedFrame;
	u32 	   Count;
	vk_bind_group_copy_cmd* Next;
};

enum {
	VK_GDI_QUEUE_FLAG_NONE,
	VK_GDI_QUEUE_FLAG_CREATION = (1 << 0),
	VK_GDI_QUEUE_FLAG_TRANSFER = (1 << 1)
};
typedef u32 vk_gdi_queue_flags;

typedef struct {
	VkImage    	  	  		   Image;
	VmaAllocation 	  		   Allocation;
	gdi_format 	  	  		   Format;
	v2i 	   	  	  		   Dim;
	u32 	   	  	  		   MipCount;
	gdi_texture_usage 		   Usage;
	gdi_swapchain Swapchain;
	vk_gdi_queue_flags         QueueFlags;
} vk_texture;

typedef struct {
	VkImageView ImageView;
	gdi_texture Texture;
	gdi_format  Format;
	v2i 		Dim;
} vk_texture_view;

typedef struct {
	VkBuffer 	  	   Buffer;
	VmaAllocation 	   Allocation;
	VkDeviceSize  	   Size;
	VkDeviceSize 	   TotalSize;
	gdi_buffer_usage   Usage;
	vk_frame_context*  LockedFrame;
	vk_cpu_buffer_push MappedUpload; //Used if usage is not dynamic
	size_t 			   MappedOffset; //Used if usage is not dynamic
	size_t 			   MappedSize; //Usage if usage is not dynamic
	u8*                MappedPtr; //Used if usage is dynamic
} vk_buffer;

typedef struct {
	VkSampler Sampler;
} vk_sampler;

typedef struct {
	VkDescriptorSetLayout 		 Layout;
	void* 						 AllocationData;
	gdi_bind_group_binding_array Bindings;
} vk_layout;

typedef struct {
	vk_bind_group_write_cmd* FirstBindGroupWriteCmd;
	vk_bind_group_write_cmd* LastBindGroupWriteCmd;
    
	vk_bind_group_copy_cmd* FirstBindGroupCopyCmd;
	vk_bind_group_copy_cmd* LastBindGroupCopyCmd;

	b32 IsDynamic;
} vk_bind_group_binding;

typedef struct {
	void* AllocationData;
    
	//Length of the array is equal to the amount of frames in the device context
	VkDescriptorSet* 	   Sets; 
	vk_bind_group_binding* Bindings;
	gdi_layout Layout;
    
	b32 ShouldUpdate;
	u64 LastUpdatedFrame;
    
} vk_bind_group;

typedef struct {
	u32 			 BindGroupCount;
	VkPipelineLayout Layout;
	VkPipeline Pipeline;
	gdi_bind_group_binding_array WritableBindings;
	VkDescriptorSetLayout WritableLayout;
    
#ifdef DEBUG_BUILD
	gdi_pass_type DEBUGType;
#endif
} vk_shader;

typedef struct {
	VkQueryPool QueryPool;
	u32         Count;
} vk_query_pool;

typedef struct vk_semaphore vk_semaphore;
typedef struct {
	gdi_swapchain Handle;
	VkSurfaceKHR   	   Surface;
	VkSwapchainKHR 	   Swapchain;
	u32 		   	   ImageCount;
	VkImage* 	   	   Images;
	gdi_texture*    	   Textures;
	gdi_texture_view*    	   TextureViews;
	vk_semaphore* 	   AcquireLocks;
	VkSurfaceFormatKHR SurfaceFormat;
	gdi_format 		   Format;
	v2i 			   Dim;
	s32 			   ImageIndex;
	b32 			   HasFailed;
} vk_swapchain;

Meta()
typedef enum {
	VK_RESOURCE_STATE_NONE Tags(stage: VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT_KHR, access: 0, layout: VK_IMAGE_LAYOUT_UNDEFINED),
	VK_RESOURCE_STATE_TRANSFER_WRITE Tags(stage: VK_PIPELINE_STAGE_2_TRANSFER_BIT_KHR, access: VK_ACCESS_2_TRANSFER_WRITE_BIT_KHR, layout: VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL),
	VK_RESOURCE_STATE_TRANSFER_READ Tags(stage: VK_PIPELINE_STAGE_2_COPY_BIT_KHR, access: VK_ACCESS_2_TRANSFER_READ_BIT_KHR, layout: VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL), 
	VK_RESOURCE_STATE_SHADER_READ Tags(stage: VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT_KHR|VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT_KHR|VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT_KHR, access: VK_ACCESS_2_SHADER_READ_BIT_KHR, layout: VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL),
	VK_RESOURCE_STATE_DEPTH Tags(stage: VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT_KHR|VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT_KHR, access:VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT_KHR | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT_KHR, layout: VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL), 
	VK_RESOURCE_STATE_MEMORY_READ Tags(stage: VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT_KHR, access: VK_ACCESS_2_MEMORY_READ_BIT_KHR, layout: VK_IMAGE_LAYOUT_GENERAL),
	VK_RESOURCE_STATE_COMPUTE_SHADER_WRITE Tags(stage: VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT_KHR, access: VK_ACCESS_2_SHADER_WRITE_BIT_KHR, layout: VK_IMAGE_LAYOUT_GENERAL),
	VK_RESOURCE_STATE_RENDER_TARGET Tags(stage: VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT_KHR, access: VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT_KHR|VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT_KHR, layout: VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL)
} vk_resource_state;

Dynamic_Array_Define(VkImageMemoryBarrier, vk_image_memory_barrier);
Dynamic_Array_Define(VkImageMemoryBarrier2KHR, vk_image_memory_barrier2);
Dynamic_Array_Define(VkSemaphoreSubmitInfoKHR, vk_semaphore_submit_info);
typedef struct {
	vk_device_context* Context;
	dynamic_vk_image_memory_barrier2_array Barriers;
	VkCommandBuffer CmdBuffer;
	b32 IsAsyncCompute;
} vk_barriers;

#include "meta/vk_meta.h"

typedef struct vk_render_pass vk_render_pass;

struct vk_render_pass {
	gdi_render_pass Base;
	gdi_texture_view RenderTargetViews[GDI_MAX_RENDER_TARGET_COUNT];
	gdi_texture_view DepthBufferView;
	v2i 			Dim;
	b32 UseViewport;
	s32 ViewportX;
	s32 ViewportY;
	s32 ViewportW;
	s32 ViewportH;
	gdi_clear_color ClearColors[GDI_MAX_RENDER_TARGET_COUNT];
	gdi_clear_depth ClearDepth;
	VkCommandBuffer CmdBuffer;
	vk_render_pass* Next;
};

typedef struct vk_texture_barrier_cmd vk_texture_barrier_cmd;
struct vk_texture_barrier_cmd {
	gdi_texture Texture;
	vk_gdi_queue_flags 		QueueFlag;
	vk_texture_barrier_cmd* Next;
};

typedef struct {
	gdi_texture Texture;
	vk_cpu_buffer_push CPU;
	gdi_texture_readback_func* Func;
	u64 UserData;
} vk_texture_readback;

typedef struct {
	gdi_buffer Buffer;
	vk_cpu_buffer_push CPU;
	gdi_buffer_readback_func* Func;
	u64 UserData;
} vk_buffer_readback;

Array_Define(vk_texture_readback);
Array_Define(vk_buffer_readback);

struct vk_semaphore {
	VkSemaphore Handle;
};

typedef struct vk_semaphore_delete_queue_entry vk_semaphore_delete_queue_entry;
struct vk_semaphore_delete_queue_entry {
	vk_semaphore 					 Entry;
	vk_semaphore_delete_queue_entry* Next;
};

typedef struct {
	vk_semaphore_delete_queue_entry* First;
	vk_semaphore_delete_queue_entry* Last;
} vk_semaphore_delete_queue;

typedef struct {
	VkSwapchainKHR Handle;
} vk_swapchain_internal;

typedef struct vk_swapchain_internal_delete_queue_entry vk_swapchain_internal_delete_queue_entry;
struct vk_swapchain_internal_delete_queue_entry {
	vk_swapchain_internal 					 Entry;
	vk_swapchain_internal_delete_queue_entry* Next;
};

typedef struct {
	vk_swapchain_internal_delete_queue_entry* First;
	vk_swapchain_internal_delete_queue_entry* Last;
} vk_swapchain_internal_delete_queue;

Meta()
typedef struct  {
	vk_texture_delete_queue 		  TextureDeleteQueue Tags(name: Texture);
	vk_texture_view_delete_queue 	  Texture_ViewDeleteQueue Tags(name: Texture_View);
	vk_buffer_delete_queue 			  BufferDeleteQueue Tags(name: Buffer);
	vk_sampler_delete_queue 		  SamplerDeleteQueue Tags(name: Sampler);
	vk_layout_delete_queue              LayoutDeleteQueue Tags(name: Layout);
	vk_bind_group_delete_queue 		  Bind_GroupDeleteQueue Tags(name: Bind_Group);
	vk_shader_delete_queue 			  ShaderDeleteQueue Tags(name: Shader);
	vk_swapchain_delete_queue 		  SwapchainDeleteQueue Tags(name: Swapchain);
	vk_semaphore_delete_queue 		  SemaphoreDeleteQueue Tags(name: Semaphore);
	vk_swapchain_internal_delete_queue Swapchain_InternalDeleteQueue Tags(name: Swapchain_Internal);
	vk_query_pool_delete_queue 		  Query_PoolDeleteQueue Tags(name: Query_Pool);
} vk_delete_queue;

struct vk_frame_thread_context {
	arena* 			Arena;
	arena* 			TempArena;
	b32    			NeedsReset;
	VkCommandPool   TransferCmdPool;
	VkCommandBuffer TransferCmdBuffer;
	vk_cpu_buffer   UploadBuffer;
    
	vk_render_pass* FreeRenderPasses;
	vk_render_pass* RenderPassesToDelete;
    
	vk_texture_barrier_cmd* FirstTextureBarrierCmd;
	vk_texture_barrier_cmd* LastTextureBarrierCmd;
    
	vk_bind_group_write_cmd* FirstBindGroupWriteCmd;
	vk_bind_group_write_cmd* LastBindGroupWriteCmd;
    
	vk_bind_group_copy_cmd* FirstBindGroupCopyCmd;
	vk_bind_group_copy_cmd* LastBindGroupCopyCmd;
	
	vk_delete_queue DeleteQueue;
    
	vk_frame_thread_context* Next;
};

typedef enum {
	VK_CMD_BUFFER_TYPE_RENDER,
	VK_CMD_BUFFER_TYPE_COMPUTE,
	VK_CMD_BUFFER_TYPE_TRANSFER
} vk_cmd_buffer_type;

typedef struct vk_cmd_buffer vk_cmd_buffer;
struct vk_cmd_buffer {
	vk_cmd_buffer_type Type;
	VkCommandBuffer Handle;
	vk_cmd_buffer* Next;
};

struct vk_frame_context {
	arena* 			TempArena;
	os_tls* 	    ThreadContextTLS;
	atomic_ptr 		TopThread;
	VkFence 		Fence;
	os_mutex*       FenceLock;
	vk_semaphore    RenderLock;
	VkCommandPool   CmdPool;
	VkCommandPool   ComputeCmdPool;
	vk_cpu_buffer 	ReadbackBuffer;
	u32 			Index;

	vk_cmd_buffer* FreeCmdBuffers;
	vk_cmd_buffer* FreeComputeCmdBuffers;

	vk_cmd_buffer* RecordedCmdBuffers;
    
	vk_texture_readback_array TextureReadbacks;
	vk_buffer_readback_array BufferReadbacks;
};

Array_Define(vk_frame_context);

Dynamic_Array_Define(VkWriteDescriptorSet, vk_write_descriptor_set);
Dynamic_Array_Define(VkCopyDescriptorSet, vk_copy_descriptor_set);

typedef struct {
	VkPhysicalDevice 				 PhysicalDevice;
	VkPhysicalDeviceProperties 		 Properties;
	VkPhysicalDeviceMemoryProperties Memory;
	u32 							 GraphicsQueueFamilyIndex;
	u32 							 PresentQueueFamilyIndex;
	u32 							 ComputeQueueFamilyIndex;
	dynamic_char_ptr_array 			 Extensions;
	VkPhysicalDeviceFeatures2KHR* 	 Features;
	b32 							 HasNullDescriptor;
	b32 							 HasDrawIndirectCount;
} vk_gpu;

struct vk_device_context {
	gdi_device_context Base;
    
	arena* Arena;
	arena* FrameArena;
    
	vk_gpu* 	GPU;
	b32 IsAsyncComputeSupported;
    
	VkDevice Device;
    
	VkQueue  GraphicsQueue;
	VkQueue  ComputeQueue;
	VkQueue  PresentQueue;
    
	//Support device features
	b32 HasNullDescriptor;
	VkBuffer NullBuffer;
	VmaAllocation NullBufferAllocation;
	VkDeviceSize NullBufferSize;
	VkImage NullImage;
	VmaAllocation NullImageAllocation;
	VkImageView NullImageView;
	VkSampler NullSampler;
    
	//Readback thread
	atomic_b32 	  ReadbackIsInitialized;
	os_thread* 	  ReadbackThread;
	os_semaphore* ReadbackSignalSemaphore;
	os_semaphore* ReadbackFinishedSemaphore;

	VkSemaphore ComputeTimelineSemaphore;
	u64 		ComputeTimelineValue;
	VkSemaphore GraphicsTimelineSemaphore;
	u64 		GraphicsTimelineValue;
	VkSemaphore TransferTimelineSemaphore;
	u64 		TransferTimelineValue;
    
	//Resources
	VmaAllocator 	 GPUAllocator;
	vk_resource_pool ResourcePool;
	os_mutex* 		 DescriptorLock;
	VkDescriptorPool DescriptorPool;
    
	//Frames
	u64 			  	   ReadbackFrameCount;
	atomic_u64 		  	   FrameCount; //Keep this atomic for the readback thread to read
	os_rw_mutex* 	  	   FrameLock;
	vk_frame_context_array Frames;
};

struct vk_gdi {
	gdi 		 			 Base;
	
	//Instance handles
	os_library*  			 Library;
	VkInstance   			 Instance;
	VkDebugUtilsMessengerEXT DebugUtils;
    
	//Devices
	size_t   		 GPUCount;
	vk_gpu*  		 GPUs;
};


#endif