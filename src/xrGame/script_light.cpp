////////////////////////////////////////////////////////////////////////////
//	Module 		: script_light.cpp
//	Description : Dynamic light source that Lua scripts can create
////////////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "script_light.h"

CScriptLight::CScriptLight()
{
	Position.set(0.f, 0.f, 0.f);
	Color.set(1.f, 0.6f, 0.3f, 1.f);
	Range = 8.f;
	Enabled = false;

	LightRender = ::Render->light_create();
	LightRender->set_type(IRender_Light::POINT);
	LightRender->set_shadow(true);
	LightRender->set_range(Range);
	LightRender->set_color(Color);
	LightRender->set_position(Position);
	LightRender->set_active(false);
}

CScriptLight::~CScriptLight()
{
	if (GlowRender)
	{
		GlowRender->set_active(false);
		GlowRender.destroy();
	}
	if (LightRender)
	{
		LightRender->set_active(false);
		LightRender.destroy();
	}
}

void CScriptLight::SetPosition(const Fvector& pos)
{
	Position.set(pos);
	LightRender->set_position(Position);
	if (GlowRender)
		GlowRender->set_position(Position);
}

void CScriptLight::SetDirection(const Fvector& dir)
{
	Fvector d = dir;
	if (d.square_magnitude() < EPS)
		d.set(0.f, -1.f, 0.f);
	d.normalize();

	Fvector right;
	right.crossproduct(Fvector().set(0.f, 1.f, 0.f), d);
	if (right.square_magnitude() < EPS)
		right.set(1.f, 0.f, 0.f);
	right.normalize();

	LightRender->set_rotation(d, right);
}

void CScriptLight::SetColor(const Fcolor& color)
{
	Color.set(color);
	LightRender->set_color(Color);
	if (GlowRender)
		GlowRender->set_color(Color);
}

void CScriptLight::SetRGB(float r, float g, float b)
{
	SetColor(Fcolor().set(r, g, b, 1.f));
}

void CScriptLight::SetRange(float range)
{
	Range = std::max(range, 0.1f);
	LightRender->set_range(Range);
}

void CScriptLight::SetType(int type)
{
	LightRender->set_type(type == 2 ? IRender_Light::SPOT : IRender_Light::POINT);
}

void CScriptLight::SetCone(float angle)
{
	LightRender->set_cone(angle);
}

void CScriptLight::SetTexture(const char* name)
{
	LightRender->set_texture(name);
}

void CScriptLight::SetShadow(bool value)
{
	LightRender->set_shadow(value);
}

void CScriptLight::SetVolumetric(bool value)
{
	LightRender->set_volumetric(value);
}

void CScriptLight::SetEnabled(bool value)
{
	Enabled = value;
	LightRender->set_active(value);
	if (GlowRender)
		GlowRender->set_active(value);
}

void CScriptLight::SetGlow(const char* texture, float radius)
{
	if (!GlowRender)
		GlowRender = ::Render->glow_create();
	GlowRender->set_texture(texture);
	GlowRender->set_radius(radius);
	GlowRender->set_color(Color);
	GlowRender->set_position(Position);
	GlowRender->set_active(Enabled);
}

void CScriptLight::SetGlowEnabled(bool value)
{
	if (GlowRender)
		GlowRender->set_active(value && Enabled);
}
