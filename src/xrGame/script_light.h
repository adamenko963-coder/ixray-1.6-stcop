////////////////////////////////////////////////////////////////////////////
//	Module 		: script_light.h
//	Description : Dynamic light source that Lua scripts can create
//	              (campfires, lamps, generators placed by mods)
////////////////////////////////////////////////////////////////////////////

#pragma once

#include "../xrScripts/script_export_space.h"
#include "../xrEngine/Render.h"

class CScriptLight
{
	ref_light	LightRender;
	ref_glow	GlowRender;
	Fvector		Position;
	Fcolor		Color;
	float		Range;
	bool		Enabled;

public:
				CScriptLight		();
				~CScriptLight		();

	void		SetPosition			(const Fvector& pos);
	void		SetDirection		(const Fvector& dir);
	void		SetColor			(const Fcolor& color);
	void		SetRGB				(float r, float g, float b);
	void		SetRange			(float range);
	void		SetType				(int type);
	void		SetCone				(float angle);
	void		SetTexture			(const char* name);
	void		SetShadow			(bool value);
	void		SetVolumetric		(bool value);
	void		SetEnabled			(bool value);
	bool		IsEnabled			() const { return Enabled; }
	void		SetGlow				(const char* texture, float radius);
	void		SetGlowEnabled		(bool value);

	DECLARE_SCRIPT_REGISTER_FUNCTION
};
