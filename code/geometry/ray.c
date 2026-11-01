// Moller-Trumbore ray/triangle intersection. Two-sided (hits both front and back faces); T is the
// distance along the (assumed unit-length) ray direction to the hit point.
export_function ray_hit Ray_Intersect_Triangle(const ray* Ray, v3 P0, v3 P1, v3 P2) {
    ray_hit Result = { false, 0.0f };

    v3 Edge1 = V3_Sub_V3(P1, P0);
    v3 Edge2 = V3_Sub_V3(P2, P0);
    v3 PVec = V3_Cross(Ray->Direction, Edge2);
    f32 Det = V3_Dot(Edge1, PVec);

    //Ray is parallel to the triangle plane.
    if(Abs(Det) < 1e-8f) return Result;

    f32 InvDet = 1.0f / Det;
    v3 TVec = V3_Sub_V3(Ray->Origin, P0);
    f32 U = V3_Dot(TVec, PVec) * InvDet;
    if(U < 0.0f || U > 1.0f) return Result;

    v3 QVec = V3_Cross(TVec, Edge1);
    f32 V = V3_Dot(Ray->Direction, QVec) * InvDet;
    if(V < 0.0f || U + V > 1.0f) return Result;

    f32 T = V3_Dot(Edge2, QVec) * InvDet;
    if(T < 0.0f) return Result;

    Result.Hit = true;
    Result.T = T;
    return Result;
}

export_function ray_hit Ray_Intersect_Cylinder_Segment(const ray* Ray, v3 SegA, v3 SegB, f32 PickRadius) {
	ray_hit Result = { false, 0.0f };
	v3 Origin = Ray->Origin;
	v3 Dir = Ray->Direction;
	v3 D = V3_Sub_V3(SegB, SegA);
	f32 SegLen = V3_Mag(D);
	if(SegLen <= 1e-6f) return Result;

	v3 U = V3_Div_S(D, SegLen);
	v3 W = V3_Sub_V3(Origin, SegA);
	f32 b = V3_Dot(Dir, U);
	f32 d = V3_Dot(Dir, W);
	f32 e = V3_Dot(U, W);
	f32 denom = 1.0f - b * b;

	f32 RayT, SegT;
	if(denom > 1e-6f) {
		RayT = (b * e - d) / denom;
		SegT = (e - b * d) / denom;
	} else {
		RayT = -d;
		SegT = e;
	}
	if(RayT < 0.0f) return Result;

	f32 ClampedSegT = Clamp(0.0f, SegT, SegLen);
	v3 P = V3_Add_V3(Origin, V3_Mul_S(Dir, RayT));
	v3 Q = V3_Add_V3(SegA, V3_Mul_S(U, ClampedSegT));
	f32 DistSq = V3_Sq_Mag(V3_Sub_V3(P, Q));
	if(DistSq > PickRadius * PickRadius) return Result;

	Result.Hit = true;
	Result.T = RayT;
	return Result;
}

export_function ray_hit Ray_Intersect_Plane_Signed(const ray* Ray, v3 PlaneOrigin, v3 PlaneNormal) {
	ray_hit Result = { false, 0.0f };
	f32 Denom = V3_Dot(Ray->Direction, PlaneNormal);
	if(Abs(Denom) < 1e-6f) return Result;
	Result.Hit = true;
	Result.T = V3_Dot(V3_Sub_V3(PlaneOrigin, Ray->Origin), PlaneNormal) / Denom;
	return Result;
}

export_function ray_hit Ray_Intersect_Plane(const ray* Ray, v3 PlaneOrigin, v3 PlaneNormal) {
	ray_hit Result = Ray_Intersect_Plane_Signed(Ray, PlaneOrigin, PlaneNormal);
	if(!Result.Hit || Result.T < 0.0f) {
		Result.Hit = false;
		Result.T = 0.0f;
	}
	return Result;
}

export_function ray_hit Ray_Intersect_Ring(const ray* Ray, v3 Center, v3 Normal, f32 Radius, f32 PickRadius) {
	ray_hit Result = { false, 0.0f };
	ray_hit PHit = Ray_Intersect_Plane(Ray, Center, Normal);
	if(!PHit.Hit) return Result;
	v3 Point = V3_Add_V3(Ray->Origin, V3_Mul_S(Ray->Direction, PHit.T));
	v3 Local = V3_Sub_V3(Point, Center);
	f32 DistFromCenter = V3_Mag(Local);
	if(Abs(DistFromCenter - Radius) > PickRadius) return Result;
	Result.Hit = true;
	Result.T = PHit.T;
	return Result;
}

export_function ray_hit Ray_Intersect_AABB(const ray* Ray, v3 Min, v3 Max) {
    ray_hit Result = { false, 0.0f };
    f32 OComp[3] = { Ray->Origin.x,    Ray->Origin.y,    Ray->Origin.z    };
    f32 DComp[3] = { Ray->Direction.x, Ray->Direction.y, Ray->Direction.z };
    f32 MnComp[3] = { Min.x, Min.y, Min.z };
    f32 MxComp[3] = { Max.x, Max.y, Max.z };
    f32 TMin = -1e30f;
    f32 TMax =  1e30f;
    for(int i = 0; i < 3; i++) {
        if(Abs(DComp[i]) < 1e-6f) {
            if(OComp[i] < MnComp[i] || OComp[i] > MxComp[i]) return Result;
        } else {
            f32 Inv = 1.0f / DComp[i];
            f32 T1 = (MnComp[i] - OComp[i]) * Inv;
            f32 T2 = (MxComp[i] - OComp[i]) * Inv;
            if(T1 > T2) { f32 Tmp = T1; T1 = T2; T2 = Tmp; }
            TMin = Max(TMin, T1);
            TMax = Min(TMax, T2);
            if(TMax < TMin) return Result;
        }
    }
    if(TMax < 0.0f) return Result;
    Result.Hit = true;
    Result.T = TMin >= 0.0f ? TMin : TMax;
    return Result;
}

export_function ray_hit Ray_Intersect_AABB_Uniform(const ray* Ray, v3 Center, f32 Size) {
	f32 H = Size * 0.5f;
	v3 Min = V3_Sub_V3(Center, V3_All(H));
	v3 Max = V3_Add_V3(Center, V3_All(H));
	return Ray_Intersect_AABB(Ray, Min, Max);
}

export_function ray_hit Ray_Intersect_OBB(const ray* Ray, const obb* Box) {
	ray_hit Result = { false, 0.0f };
	if(Box->HalfExtent.x <= 0.0f || Box->HalfExtent.y <= 0.0f || Box->HalfExtent.z <= 0.0f) {
		return Result;
	}

	m4_affine ModelToWorld = M4_Affine_Transform(Box->Center, &Box->Orientation, Box->HalfExtent);
	m4_affine WorldToModel = M4_Affine_Inverse(&ModelToWorld);

	v3 LocalOrigin = V4_Mul_M4_Affine(V4(Ray->Origin.x, Ray->Origin.y, Ray->Origin.z, 1.0f), &WorldToModel);
	v3 LocalDirection = V4_Mul_M4_Affine(V4(Ray->Direction.x, Ray->Direction.y, Ray->Direction.z, 0.0f), &WorldToModel);

	ray LocalRay = {
		.Origin = LocalOrigin,
		.Direction = LocalDirection,
	};
	return Ray_Intersect_AABB(&LocalRay, V3_All(-1.0f), V3_All(1.0f));
}

export_function b32 Ray_Project_To_Axis(const ray* Ray, v3 LineOrigin, v3 Axis, f32* OutT) {
	v3 Origin = Ray->Origin;
	v3 Dir = Ray->Direction;
	v3 W = V3_Sub_V3(Origin, LineOrigin);
	f32 b = V3_Dot(Dir, Axis);
	f32 d = V3_Dot(Dir, W);
	f32 e = V3_Dot(Axis, W);
	f32 denom = 1.0f - b * b;
	if(denom < 1e-6f) return false;
	*OutT = (e - b * d) / denom;
	return true;
}
