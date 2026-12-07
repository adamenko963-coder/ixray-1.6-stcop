////////////////////////////////////////////////////////////////////////////
//	Module 		: script_light_script.cpp
//	Description : Lua export of script_light
//
//	local l = script_light()
//	l:set_position(pos)        l:set_rgb(1.0, 0.55, 0.2)
//	l:set_range(10)            l:set_shadow(true)
//	l:set_type(2)              -- 1 point (default), 2 spot
//	l:set_direction(dir)       l:set_cone(math.rad(60))
//	l:set_texture("internal\\internal_light_attpoint")
//	l:set_glow("glow\\glow_orange", 0.6)
//	l:set_enabled(true)        l:enabled()
//	The light lives while the Lua object lives; disable it before dropping it.
////////////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "pch_script.h"
#include "script_light.h"

using namespace luabind;

#pragma optimize("s",on)
void CScriptLight::script_register(lua_State* L)
{
	module(L)
	[
		class_<CScriptLight>("script_light")
			.def(constructor<>())
			.def("set_position",	&CScriptLight::SetPosition)
			.def("set_direction",	&CScriptLight::SetDirection)
			.def("set_color",		&CScriptLight::SetColor)
			.def("set_rgb",			&CScriptLight::SetRGB)
			.def("set_range",		&CScriptLight::SetRange)
			.def("set_type",		&CScriptLight::SetType)
			.def("set_cone",		&CScriptLight::SetCone)
			.def("set_texture",		&CScriptLight::SetTexture)
			.def("set_shadow",		&CScriptLight::SetShadow)
			.def("set_volumetric",	&CScriptLight::SetVolumetric)
			.def("set_enabled",		&CScriptLight::SetEnabled)
			.def("enabled",			&CScriptLight::IsEnabled)
			.def("set_glow",		&CScriptLight::SetGlow)
			.def("set_glow_enabled",&CScriptLight::SetGlowEnabled)
	];
}
