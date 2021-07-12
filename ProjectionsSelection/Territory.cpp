using namespace System;

#include "Territory.h"

String ^Territory::ToString()
{
	return String::IsNullOrWhiteSpace(Name) ? "not defined" : Name;
}