function im_gdi* IM_GDI_Get() {
	gdi_device_context* Context = GDI_Get_Device_Context();
	im_gdi* Result = (im_gdi*)OS_TLS_Get(Context->IMThreadLocalStorage);
	if (!Result) {
		arena* Arena = Arena_Create(String_Lit("IM GDI"));
		Result = Arena_Push_Struct(Arena, im_gdi);
		Result->Arena = Arena;
        
		gdi_buffer_create_info VtxBufferInfo = {
			.Size = IM_MAX_VTX_BUFFER_SIZE,
			.Usage = GDI_BUFFER_USAGE_VTX|GDI_BUFFER_USAGE_DYNAMIC
		};
        
		gdi_buffer_create_info IdxBufferInfo = {
			.Size = IM_MAX_IDX_BUFFER_SIZE,
			.Usage = GDI_BUFFER_USAGE_IDX|GDI_BUFFER_USAGE_DYNAMIC
		};
        
		Result->VtxBuffer = GDI_Create_Buffer(&VtxBufferInfo);
		Result->IdxBuffer = GDI_Create_Buffer(&IdxBufferInfo);
        
		/*Append to link list atomically*/
		for(;;) {
			im_gdi* OldTop = (im_gdi*)Atomic_Load_Ptr(&Context->TopIM);
			Result->Next = OldTop;
			if(Atomic_Compare_Exchange_Ptr(&Context->TopIM, OldTop, Result) == OldTop) {
				break;
			}
		}
        
		Result->VtxBufferPtr = (u8*)GDI_Map_Buffer(Result->VtxBuffer, 0, 0);
		Result->IdxBufferPtr = (u8*)GDI_Map_Buffer(Result->IdxBuffer, 0, 0);
        
		OS_TLS_Set(Context->IMThreadLocalStorage, Result);
	}
    
	if (Result->IsReset) {
		Result->VtxBufferPtr = (u8*)GDI_Map_Buffer(Result->VtxBuffer, 0, 0);
		Result->IdxBufferPtr = (u8*)GDI_Map_Buffer(Result->IdxBuffer, 0, 0);
		Result->IsReset = false;
	}
    
	return Result;
}

export_function void IM_Flush(gdi_render_pass* RenderPass) {
	im_gdi* IM = IM_GDI_Get();
	
	u32 IdxCount = (u32)((IM->IdxBufferUsed - IM->LastIdxBufferUsed)/sizeof(u32));
	u32 IdxOffset = (u32)(IM->LastIdxBufferUsed / sizeof(u32));
    
	if (IdxCount) {
		Render_Set_Vtx_Buffer(RenderPass, 0, IM->VtxBuffer);
		Render_Set_Idx_Buffer(RenderPass, IM->IdxBuffer, GDI_IDX_FORMAT_32_BIT);
		Render_Draw_Idx(RenderPass, IdxCount, IdxOffset, 0);
	}
    
	IM->LastVtxBufferUsed = IM->VtxBufferUsed;
	IM->LastIdxBufferUsed = IM->IdxBufferUsed;
}

export_function u32 IM_Push(const void* Vtx, size_t Size) {
	im_gdi* IM = IM_GDI_Get();
	IM->VtxBufferUsed = Align(IM->VtxBufferUsed, Size);
	u32 Idx = (u32)(IM->VtxBufferUsed / Size);
	Memory_Copy(IM->VtxBufferPtr + IM->VtxBufferUsed, Vtx, Size);
	IM->VtxBufferUsed += Size;
	Assert(IM->VtxBufferUsed <= IM_MAX_VTX_BUFFER_SIZE);
	return Idx;
}

export_function void IM_Push_Idx(u32 Idx) {
	im_gdi* IM = IM_GDI_Get();
	Memory_Copy(IM->IdxBufferPtr + IM->IdxBufferUsed, &Idx, sizeof(u32));
	IM->IdxBufferUsed += sizeof(u32);
	Assert(IM->IdxBufferUsed < IM_MAX_IDX_BUFFER_SIZE);
}

export_function void IM_Push_Vtx(const void* Vtx, size_t Size) {
	im_gdi* IM = IM_GDI_Get();
	u32 Idx = IM_Push(Vtx, Size);
	IM_Push_Idx(Idx);
}

export_function void IM_Push_Rect2D_Color(v2 Min, v2 Max, v4 Color) {
	im_vtx_v2_c v0 = { .P = Min, .C = Color };
	im_vtx_v2_c v1 = { .P = V2(Min.x, Max.y), .C = Color };
	im_vtx_v2_c v2 = { .P = Max, .C = Color };
	im_vtx_v2_c v3 = { .P = V2(Max.x, Min.y), .C = Color };
    
	u32 i0 = IM_Push(&v0, sizeof(im_vtx_v2_c));
	u32 i1 = IM_Push(&v1, sizeof(im_vtx_v2_c));
	u32 i2 = IM_Push(&v2, sizeof(im_vtx_v2_c));
	u32 i3 = IM_Push(&v3, sizeof(im_vtx_v2_c));
	
	IM_Push_Idx(i0);
	IM_Push_Idx(i1);
	IM_Push_Idx(i2);
    
	IM_Push_Idx(i2);
	IM_Push_Idx(i3);
	IM_Push_Idx(i0);
}

export_function void IM_Push_Rect2D_Color_UV(v2 Min, v2 Max, v2 UVMin, v2 UVMax, v4 Color) {
	im_vtx_v2_uv2_c v0 = { .P = Min, .UV = UVMin, .C = Color };
	im_vtx_v2_uv2_c v1 = { .P = V2(Min.x, Max.y), .UV = V2(UVMin.x, UVMax.y), .C = Color };
	im_vtx_v2_uv2_c v2 = { .P = Max, .UV = UVMax, .C = Color };
	im_vtx_v2_uv2_c v3 = { .P = V2(Max.x, Min.y), .UV = V2(UVMax.x, UVMin.y), .C = Color };
    
	u32 i0 = IM_Push(&v0, sizeof(im_vtx_v2_uv2_c));
	u32 i1 = IM_Push(&v1, sizeof(im_vtx_v2_uv2_c));
	u32 i2 = IM_Push(&v2, sizeof(im_vtx_v2_uv2_c));
	u32 i3 = IM_Push(&v3, sizeof(im_vtx_v2_uv2_c));
	
	IM_Push_Idx(i0);
	IM_Push_Idx(i1);
	IM_Push_Idx(i2);
    
	IM_Push_Idx(i2);
	IM_Push_Idx(i3);
	IM_Push_Idx(i0);
}

export_function void IM_Push_Rect2D_Color_UV_Norm(v2 Min, v2 Max, v4 Color) {
	IM_Push_Rect2D_Color_UV(Min, Max, V2_Zero(), V2_All(1.0f), Color);
}

export_function void IM_Push_Line3D(v3 P0, v3 P1) {
	IM_Push_Vtx(&P0, sizeof(v3));
	IM_Push_Vtx(&P1, sizeof(v3));
}

export_function void IM_Push_Triangle3D(v3 P0, v3 P1, v3 P2) {
	IM_Push_Vtx(&P0, sizeof(v3));
	IM_Push_Vtx(&P1, sizeof(v3));
	IM_Push_Vtx(&P2, sizeof(v3));
}

export_function void IM_Push_Triangle2D_Color(v2 P0, v2 P1, v2 P2, v4 Color) {
	im_vtx_v2_c v0 = { .P = P0, .C = Color };
	im_vtx_v2_c v1 = { .P = P1, .C = Color };
	im_vtx_v2_c v2 = { .P = P2, .C = Color };
    
	IM_Push_Vtx(&v0, sizeof(im_vtx_v2_c));
	IM_Push_Vtx(&v1, sizeof(im_vtx_v2_c));
	IM_Push_Vtx(&v2, sizeof(im_vtx_v2_c));
}

export_function void IM_Push_Triangle3D_Color(v3 P0, v3 P1, v3 P2, v4 Color) {
	im_vtx_v3_c v0 = { .P = P0, .C = Color };
	im_vtx_v3_c v1 = { .P = P1, .C = Color };
	im_vtx_v3_c v2 = { .P = P2, .C = Color };
    
	IM_Push_Vtx(&v0, sizeof(im_vtx_v3_c));
	IM_Push_Vtx(&v1, sizeof(im_vtx_v3_c));
	IM_Push_Vtx(&v2, sizeof(im_vtx_v3_c));
}

function void IM_Push_Quad3D_Color(v3 A, v3 B, v3 C, v3 D, v4 Color) {
	IM_Push_Triangle3D_Color(A, B, C, Color);
	IM_Push_Triangle3D_Color(A, C, D, Color);
}

function v3 IM_Box_Corner(v3 Center, v3 X, v3 Y, v3 Z, f32 Sx, f32 Sy, f32 Sz) {
	return V3_Add_V3(Center, V3_Add_V3(V3_Mul_S(X, Sx), V3_Add_V3(V3_Mul_S(Y, Sy), V3_Mul_S(Z, Sz))));
}

export_function void IM_Push_Box3D_Color(v3 Center, m3 Basis, v3 Size, v4 Color) {
	v3 Half = V3_Mul_S(Size, 0.5f);
	v3 X = V3_Mul_S(Basis.x, Half.x);
	v3 Y = V3_Mul_S(Basis.y, Half.y);
	v3 Z = V3_Mul_S(Basis.z, Half.z);
	v3 C000 = IM_Box_Corner(Center, X, Y, Z, -1.0f, -1.0f, -1.0f);
	v3 C100 = IM_Box_Corner(Center, X, Y, Z,  1.0f, -1.0f, -1.0f);
	v3 C010 = IM_Box_Corner(Center, X, Y, Z, -1.0f,  1.0f, -1.0f);
	v3 C110 = IM_Box_Corner(Center, X, Y, Z,  1.0f,  1.0f, -1.0f);
	v3 C001 = IM_Box_Corner(Center, X, Y, Z, -1.0f, -1.0f,  1.0f);
	v3 C101 = IM_Box_Corner(Center, X, Y, Z,  1.0f, -1.0f,  1.0f);
	v3 C011 = IM_Box_Corner(Center, X, Y, Z, -1.0f,  1.0f,  1.0f);
	v3 C111 = IM_Box_Corner(Center, X, Y, Z,  1.0f,  1.0f,  1.0f);
	IM_Push_Quad3D_Color(C000, C100, C110, C010, Color);
	IM_Push_Quad3D_Color(C001, C011, C111, C101, Color);
	IM_Push_Quad3D_Color(C000, C001, C101, C100, Color);
	IM_Push_Quad3D_Color(C010, C110, C111, C011, Color);
	IM_Push_Quad3D_Color(C000, C010, C011, C001, Color);
	IM_Push_Quad3D_Color(C100, C101, C111, C110, Color);
}

export_function void IM_Push_Cylinder3D_Color(v3 Origin, v3 Direction, f32 Radius, f32 Height, v4 Color) {
	if(Radius <= 0.0f || Height <= 0.0f || V3_Sq_Mag(Direction) < 1.0e-12f) {
		return;
	}
	m3 Basis = M3_Basis(V3_Norm(Direction));
	u32 Segments = 12;
	v3 Bottom[12];
	v3 Top[12];
	v3 Axis = V3_Mul_S(Basis.z, Height);
	for(u32 Segment = 0; Segment < Segments; Segment++) {
		f32 Phi = TAU * (f32)Segment / (f32)Segments;
		v3 Radial = V3_Mul_M3(V3(Cos_F32(Phi) * Radius, Sin_F32(Phi) * Radius, 0.0f), &Basis);
		Bottom[Segment] = V3_Add_V3(Origin, Radial);
		Top[Segment] = V3_Add_V3(Bottom[Segment], Axis);
	}
	v3 TopCenter = V3_Add_V3(Origin, Axis);
	for(u32 Segment = 0; Segment < Segments; Segment++) {
		u32 Next = (Segment + 1) % Segments;
		IM_Push_Quad3D_Color(Bottom[Segment], Bottom[Next], Top[Next], Top[Segment], Color);
		IM_Push_Triangle3D_Color(Origin, Bottom[Next], Bottom[Segment], Color);
		IM_Push_Triangle3D_Color(TopCenter, Top[Segment], Top[Next], Color);
	}
}

export_function void IM_Push_Cone3D_Color(v3 Origin, v3 Direction, f32 Radius, f32 Height, v4 Color) {
	if(Radius <= 0.0f || Height <= 0.0f || V3_Sq_Mag(Direction) < 1.0e-12f) {
		return;
	}
	m3 Basis = M3_Basis(V3_Norm(Direction));
	u32 Segments = 12;
	v3 Apex = V3_Add_V3(Origin, V3_Mul_S(Basis.z, Height));
	v3 Ring[12];
	for(u32 Segment = 0; Segment < Segments; Segment++) {
		f32 Phi = TAU * (f32)Segment / (f32)Segments;
		Ring[Segment] = V3_Add_V3(Origin, V3_Mul_M3(V3(Cos_F32(Phi) * Radius, Sin_F32(Phi) * Radius, 0.0f), &Basis));
	}
	for(u32 Segment = 0; Segment < Segments; Segment++) {
		u32 Next = (Segment + 1) % Segments;
		IM_Push_Triangle3D_Color(Apex, Ring[Segment], Ring[Next], Color);
		IM_Push_Triangle3D_Color(Origin, Ring[Next], Ring[Segment], Color);
	}
}

export_function void IM_Push_Sphere3D_Color(v3 Center, f32 Radius, v4 Color) {
	if(Radius <= 0.0f) {
		return;
	}
	u32 Stacks = 6;
	u32 Slices = 10;
	for(u32 Stack = 0; Stack < Stacks; Stack++) {
		f32 T0 = PI * (f32)Stack / (f32)Stacks;
		f32 T1 = PI * (f32)(Stack + 1) / (f32)Stacks;
		f32 R0 = Sin_F32(T0) * Radius;
		f32 R1 = Sin_F32(T1) * Radius;
		f32 Z0 = Cos_F32(T0) * Radius;
		f32 Z1 = Cos_F32(T1) * Radius;
		for(u32 Slice = 0; Slice < Slices; Slice++) {
			f32 P0 = TAU * (f32)Slice / (f32)Slices;
			f32 P1 = TAU * (f32)(Slice + 1) / (f32)Slices;
			v3 A = V3_Add_V3(Center, V3(R0 * Cos_F32(P0), R0 * Sin_F32(P0), Z0));
			v3 B = V3_Add_V3(Center, V3(R0 * Cos_F32(P1), R0 * Sin_F32(P1), Z0));
			v3 C = V3_Add_V3(Center, V3(R1 * Cos_F32(P1), R1 * Sin_F32(P1), Z1));
			v3 D = V3_Add_V3(Center, V3(R1 * Cos_F32(P0), R1 * Sin_F32(P0), Z1));
			IM_Push_Quad3D_Color(A, B, C, D, Color);
		}
	}
}

export_function void IM_Push_Ring3D_Color(v3 Center, v3 Axis, f32 Radius, f32 Tube, v4 Color) {
	if(Radius <= 0.0f || Tube <= 0.0f || V3_Sq_Mag(Axis) < 1.0e-12f) {
		return;
	}
	m3 Basis = M3_Basis(V3_Norm(Axis));
	u32 Major = 40;
	u32 Minor = 6;
	v3 First[6];
	v3 Prev[6];
	for(u32 MajorIndex = 0; MajorIndex < Major; MajorIndex++) {
		f32 MajorAngle = TAU * (f32)MajorIndex / (f32)Major;
		v3 Radial = V3_Add_V3(V3_Mul_S(Basis.x, Cos_F32(MajorAngle)), V3_Mul_S(Basis.y, Sin_F32(MajorAngle)));
		v3 Spine = V3_Add_V3(Center, V3_Mul_S(Radial, Radius));
		v3 Curr[6];
		for(u32 MinorIndex = 0; MinorIndex < Minor; MinorIndex++) {
			f32 MinorAngle = TAU * (f32)MinorIndex / (f32)Minor;
			v3 Offset = V3_Add_V3(V3_Mul_S(Radial, Cos_F32(MinorAngle) * Tube), V3_Mul_S(Basis.z, Sin_F32(MinorAngle) * Tube));
			Curr[MinorIndex] = V3_Add_V3(Spine, Offset);
		}
		if(MajorIndex == 0) {
			for(u32 MinorIndex = 0; MinorIndex < Minor; MinorIndex++) {
				First[MinorIndex] = Curr[MinorIndex];
			}
		} else {
			for(u32 MinorIndex = 0; MinorIndex < Minor; MinorIndex++) {
				u32 NextMinor = (MinorIndex + 1) % Minor;
				IM_Push_Quad3D_Color(Prev[MinorIndex], Curr[MinorIndex], Curr[NextMinor], Prev[NextMinor], Color);
			}
		}
		for(u32 MinorIndex = 0; MinorIndex < Minor; MinorIndex++) {
			Prev[MinorIndex] = Curr[MinorIndex];
		}
	}
	for(u32 MinorIndex = 0; MinorIndex < Minor; MinorIndex++) {
		u32 NextMinor = (MinorIndex + 1) % Minor;
		IM_Push_Quad3D_Color(Prev[MinorIndex], First[MinorIndex], First[NextMinor], Prev[NextMinor], Color);
	}
}

export_function void IM_Push_Rect3D_With_UV_And_Norm(v3 P0, v3 P1) {
    im_vtx_v3_n3_uv2 Vertices[] = {
        { .P = V3(P0.x, P0.y, P1.z), .N = G_ZAxis, .UV = V2(0.0f, 1.0f) },
        { .P = V3(P1.x, P0.y, P1.z), .N = G_ZAxis, .UV = V2(1.0f, 1.0f) },
        { .P = V3(P1.x, P1.y, P1.z), .N = G_ZAxis, .UV = V2(1.0f, 0.0f) },
        { .P = V3(P0.x, P1.y, P1.z), .N = G_ZAxis, .UV = V2(0.0f, 0.0f) },
        
        { .P = V3(P1.x, P0.y, P1.z), .N = G_XAxis, .UV = V2(0.0f, 1.0f) },
        { .P = V3(P1.x, P0.y, P0.z), .N = G_XAxis, .UV = V2(1.0f, 1.0f) },
        { .P = V3(P1.x, P1.y, P0.z), .N = G_XAxis, .UV = V2(1.0f, 0.0f) },
        { .P = V3(P1.x, P1.y, P1.z), .N = G_XAxis, .UV = V2(0.0f, 0.0f) },
        
        { .P = V3(P1.x, P0.y, P0.z), .N = V3_Negate(G_ZAxis), .UV = V2(0.0f, 1.0f) },
        { .P = V3(P0.x, P0.y, P0.z), .N = V3_Negate(G_ZAxis), .UV = V2(1.0f, 1.0f) },
        { .P = V3(P0.x, P1.y, P0.z), .N = V3_Negate(G_ZAxis), .UV = V2(1.0f, 0.0f) },
        { .P = V3(P1.x, P1.y, P0.z), .N = V3_Negate(G_ZAxis), .UV = V2(0.0f, 0.0f) },
        
        { .P = V3(P0.x, P0.y, P0.z), .N = V3_Negate(G_XAxis), .UV = V2(0.0f, 1.0f) },
        { .P = V3(P0.x, P0.y, P1.z), .N = V3_Negate(G_XAxis), .UV = V2(1.0f, 1.0f) },
        { .P = V3(P0.x, P1.y, P1.z), .N = V3_Negate(G_XAxis), .UV = V2(1.0f, 0.0f) },
        { .P = V3(P0.x, P1.y, P0.z), .N = V3_Negate(G_XAxis), .UV = V2(0.0f, 0.0f) },
        
        { .P = V3(P0.x, P1.y, P1.z), .N = G_YAxis, .UV = V2(0.0f, 1.0f) },
        { .P = V3(P1.x, P1.y, P1.z), .N = G_YAxis, .UV = V2(1.0f, 1.0f) },
        { .P = V3(P1.x, P1.y, P0.z), .N = G_YAxis, .UV = V2(1.0f, 0.0f) }, 
        { .P = V3(P0.x, P1.y, P0.z), .N = G_YAxis, .UV = V2(0.0f, 0.0f) },
        
        { .P = V3(P0.x, P0.y, P0.z), .N = V3_Negate(G_YAxis), .UV = V2(0.0f, 1.0f) },
        { .P = V3(P1.x, P0.y, P0.z), .N = V3_Negate(G_YAxis), .UV = V2(1.0f, 1.0f) },
        { .P = V3(P1.x, P0.y, P1.z), .N = V3_Negate(G_YAxis), .UV = V2(1.0f, 0.0f) },
        { .P = V3(P0.x, P0.y, P1.z), .N = V3_Negate(G_YAxis), .UV = V2(0.0f, 0.0f) }
        
    };
    
    for(u32 i = 0; i < Array_Count(Vertices); i += 4) {
        u32 i0 = IM_Push(&Vertices[i+0], sizeof(im_vtx_v3_n3_uv2));
        u32 i1 = IM_Push(&Vertices[i+1], sizeof(im_vtx_v3_n3_uv2));
        u32 i2 = IM_Push(&Vertices[i+2], sizeof(im_vtx_v3_n3_uv2));
        u32 i3 = IM_Push(&Vertices[i+3], sizeof(im_vtx_v3_n3_uv2));
        
        IM_Push_Idx(i0);
        IM_Push_Idx(i1);
        IM_Push_Idx(i2);
        
        IM_Push_Idx(i2);
        IM_Push_Idx(i3);
        IM_Push_Idx(i0);
    }
}