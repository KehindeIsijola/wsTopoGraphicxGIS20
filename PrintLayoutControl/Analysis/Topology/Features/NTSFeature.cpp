#include "NTSFeature.h"
#include "IAttributesTable.h"

using namespace System;
using namespace System::Diagnostics;
using namespace System::Text;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GoingOut
	{

		Geometry ^NTSFeature::Geometry::get()
		{
			return geometry;
		}

		void NTSFeature::Geometry::set(Geometry ^value)
		{
			geometry = value;
		}

		IAttributesTable ^NTSFeature::Attributes::get()
		{
			return attributes;
		}

		void NTSFeature::Attributes::set(IAttributesTable ^value)
		{
			attributes = value;
		}

		NTSFeature::NTSFeature(Geometry ^geometry, IAttributesTable ^attributes) : NTSFeature()
		{
			this->geometry = geometry;
			this->attributes = attributes;
		}

		NTSFeature::NTSFeature()
		{
		}
	}
}
