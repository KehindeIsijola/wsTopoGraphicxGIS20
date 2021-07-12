using namespace System;

#include "RectangleEM.h"

using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		[ExtensionAttribute]
		bool RectangleEM::IntersectsWith(Rectangle ^self, RectangleF ^other)
		{
			Rectangle temp = Rectangle(safe_cast<int>(other->X), safe_cast<int>(other->Y), safe_cast<int>(other->Width), safe_cast<int>(other->Height));
			return self->IntersectsWith(temp);
		}
	}
}
