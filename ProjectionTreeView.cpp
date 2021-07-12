#include "stdafx.h"
#include "ProjectionTreeView.h"

CString Territory::ToString()
{
	return Name.IsEmpty() ? "not defined" : Name;
}

Envelope CoordinateSystem::getExtents()
{
	Envelope env = new Envelope();
	env->SetBounds(Left, Right, Bottom, Top);
	return env;
}

CString CoordinateSystem::ToString()
{
	return Name.IsEmpty() ? "not defined" : Name;
}

CoordinateSystem::CoordinateSystem()
{
	getDialects = new List<CString>();
}

bool CoordinateSystem::Filter(CString token)
{
	if (token.IsEmpty())
	{
		return true;    // all nodes are ok for empty token
	}

	return Code.ToString().StartsWith(token) || Name.ContainsIgnoreCase(token);
}
