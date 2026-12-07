// ZMOD: screen-space outline around selected objects (build preview etc.)
//
// 1) every outlined visual is drawn (no depth test) into a mask render target
//    with its outline colour, so it is "visible" through grass and walls;
// 2) a fullscreen pass draws the colour on mask edges (and a faint fill
//    inside) over the final back buffer.
// Shaders: gamedata/shaders/d3d11/zmod_outline_mask.xml / zmod_outline_edge.xml

#include "stdafx.h"
#include "../xrRender/FHierrarhyVisual.h"
#include "../xrRender/SkeletonCustom.h"
#include "../xrRender/SkeletonX.h"
#include "../xrRender/FSkinned.h"
#include "../../xrEngine/fmesh.h"

void CRender::add_Outline(IRenderVisual* V, const Fmatrix& xform, const Fcolor& color)
{
	if (m_zmod_outlines_frame != Device.dwFrame)
	{
		m_zmod_outlines.clear();
		m_zmod_outlines_frame = Device.dwFrame;
	}
	if (!V)
		return;
	zmod_outline_item it;
	it.V = (dxRender_Visual*)V;
	it.X = xform;
	it.C = color;
	m_zmod_outlines.push_back(it);
}

// skinning mode of a leaf visual -> index into m_zmod_outline_mask
static int zmod_skin_index(dxRender_Visual* V)
{
	if (V->Type == MT_SKELETON_GEOMDEF_PM || V->Type == MT_SKELETON_GEOMDEF_ST)
	{
		CSkeletonX* X = (V->Type == MT_SKELETON_GEOMDEF_PM)
			? static_cast<CSkeletonX*>(static_cast<CSkeletonX_PM*>(V))
			: static_cast<CSkeletonX*>(static_cast<CSkeletonX_ST*>(V));
		if (X)
		{
			switch (X->zmod_RenderMode())
			{
			case 2: return 1;	// RM_SKINNING_1B
			case 3: return 2;	// RM_SKINNING_2B
			case 4: return 3;	// RM_SKINNING_3B
			case 5: return 4;	// RM_SKINNING_4B
			default: return 0;	// RM_SINGLE, RM_SKINNING_SOFT -> plain vertices
			}
		}
	}
	return 0;
}

void CRender::zmod_outline_draw_visual(dxRender_Visual* V, const Fmatrix& X, const Fcolor& C)
{
	if (!V)
		return;

	switch (V->Type)
	{
	case MT_HIERRARHY:
	{
		FHierrarhyVisual* H = (FHierrarhyVisual*)V;
		for (dxRender_Visual* child : H->children)
			zmod_outline_draw_visual(child, X, C);
		return;
	}
	case MT_SKELETON_ANIM:
	case MT_SKELETON_RIGID:
	{
		CKinematics* K = (CKinematics*)V;
		K->CalculateBones(TRUE);
		for (dxRender_Visual* child : K->children)
			zmod_outline_draw_visual(child, X, C);
		return;
	}
	case MT_NORMAL:
	case MT_PROGRESSIVE:
	case MT_SKELETON_GEOMDEF_PM:
	case MT_SKELETON_GEOMDEF_ST:
		break;
	default:
		return;		// particles, trees, lods etc. - not outlined
	}

	const int si = zmod_skin_index(V);
	ref_shader& sh = m_zmod_outline_mask[si];
	if (!sh || !sh->E[0])
		return;

	RCache.set_xform_world(X);
	RCache.set_Element(sh->E[0]);
	RCache.set_c("zmod_outline_color", C.r, C.g, C.b, 1.f);
	V->Render(1.f);
}

void CRender::render_outlines()
{
	if (m_zmod_outlines_frame != Device.dwFrame || m_zmod_outlines.empty())
		return;

	if (!m_zmod_outline_ready)
	{
		m_zmod_outline_ready = true;
		// one mask shader per vertex layout (same way the engine compiles model shaders)
		const int modes[5] = { -1, 1, 2, 3, 4 };
		for (int i = 0; i < 5; ++i)
		{
			Engine.External.SetSkinningMode(modes[i]);
			string32 tex;
			xr_sprintf(tex, "zmod_skin_%d", i);
			m_zmod_outline_mask[i].create("zmod_outline_mask", tex);
		}
		Engine.External.SetSkinningMode();
		m_zmod_outline_edge.create("zmod_outline_edge", "zmod_edge");
	}
	if (!m_zmod_outline_edge || !m_zmod_outline_edge->E[0] || !Target->rt_zmod_outline)
	{
		m_zmod_outlines.clear();
		return;
	}

	const u32 saved_phase = phase;
	phase = PHASE_SMAP;		// skip "previous frame" matrices for motion vectors

	const u32 w = (u32)RCache.get_target_width();
	const u32 h = (u32)RCache.get_target_height();

	// ---- 1. mask ----
	Target->u_setrt(w, h, Target->rt_zmod_outline->pRT, nullptr, nullptr, nullptr);
	FLOAT clear[4] = { 0.f, 0.f, 0.f, 0.f };
	RContext->ClearRenderTargetView(Target->rt_zmod_outline->pRT, clear);

	RCache.set_xform_view(Device.mView);
	RCache.set_xform_project(Device.mProject);
	RCache.set_CullMode(CULL_NONE);
	RCache.set_Stencil(FALSE);

	for (zmod_outline_item& it : m_zmod_outlines)
		zmod_outline_draw_visual(it.V, it.X, it.C);

	RCache.set_xform_world(Fidentity);

	// ---- 2. edges over the final image ----
	Target->u_setrt(w, h, Target->rt_Back_Buffer->pRT, nullptr, nullptr, nullptr);
	RCache.set_CullMode(CULL_NONE);
	RCache.set_Stencil(FALSE);

	u32 Offset = 0;
	const float d_Z = EPS_S;
	const float d_W = 1.0f;
	const u32 color = color_rgba(255, 255, 255, 255);
	FVF::TL* pv = (FVF::TL*)RCache.Vertex.Lock(4, Target->zmod_g_combine()->vb_stride, Offset);
	pv->set(0.f, (float)h, d_Z, d_W, color, 0.f, 1.f); pv++;
	pv->set(0.f, 0.f, d_Z, d_W, color, 0.f, 0.f); pv++;
	pv->set((float)w, (float)h, d_Z, d_W, color, 1.f, 1.f); pv++;
	pv->set((float)w, 0.f, d_Z, d_W, color, 1.f, 0.f); pv++;
	RCache.Vertex.Unlock(4, Target->zmod_g_combine()->vb_stride);

	RCache.set_Element(m_zmod_outline_edge->E[0]);
	RCache.set_c("zmod_outline_params", 3.f, 0.12f, 0.f, 0.f);	// radius px, fill alpha
	RCache.set_Geometry(Target->zmod_g_combine());
	RCache.Render(D3DPT_TRIANGLELIST, Offset, 0, 4, 0, 2);

	phase = saved_phase;
	m_zmod_outlines.clear();
}
