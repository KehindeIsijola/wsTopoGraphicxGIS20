using namespace System;

#include "CoordinateSystem.h"

String ^CoordinateSystem::ToString()
{
	return String::IsNullOrWhiteSpace(Name) ? "not defined" : Name;
}

CoordinateSystem::CoordinateSystem()
{
	Dialects = gcnew List<String^>();
}

IEnvelope ^CoordinateSystem::Extents::get()
{
	auto env = gcnew Envelope();
	env->SetBounds(Left, Right, Bottom, Top);
	return env;
}

bool CoordinateSystem::Filter(String ^token)
{
	if (String::IsNullOrWhiteSpace(token))
	{
		return true; // all nodes are ok for empty token
	}

	return Code.ToString()->StartsWith(token) || Name->ContainsIgnoreCase(token);
}