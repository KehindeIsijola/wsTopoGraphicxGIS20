using namespace System;

#include "ProjectionDialect.h"

ProjectionDialect::ProjectionDialect(String ^proj)
{
	Definition = proj;

	auto projTest = gcnew SpatialReference();
	Format = projTest->ImportFromProj4(Definition) ? DialectFormat::Proj4 : DialectFormat::WKT;
}