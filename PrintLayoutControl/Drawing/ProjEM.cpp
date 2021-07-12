#include "ProjEM.h"
#include "IProj.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Coordinate ^ProjEM::PixelToProj(IProj ^self, System::Drawing::Point ^position)
		{
			double x = Convert::ToDouble(position->X);
			double y = Convert::ToDouble(position->Y);
			if (self != nullptr && self->GeographicExtents != nullptr)
			{
				x = x * self->GeographicExtents->Width / self->ImageRectangle->Width + self->GeographicExtents->Minimum.X;
				y = self->GeographicExtents->Maximum.Y - y * self->GeographicExtents->Height / self->ImageRectangle->Height;
			}
			return gcnew Coordinate(x, y, 0.0);
		}

		IEnvelope ^ProjEM::PixelToProj(IProj ^self, Rectangle ^rect)
		{
			System::Drawing::Point ^tl = gcnew System::Drawing::Point(rect->X, rect->Y);
			System::Drawing::Point ^br = gcnew System::Drawing::Point(rect->Right, rect->Bottom);
			Coordinate ^topLeft = PixelToProj(self, tl);
			Coordinate ^bottomRight = PixelToProj(self, br);
			return gcnew Envelope(topLeft->X, bottomRight->X, topLeft->Y, bottomRight->Y);
		}

		List<IEnvelope^> ^ProjEM::PixelToProj(IProj ^self, List<Rectangle^> ^clipRects)
		{
			List<IEnvelope^> ^result = gcnew List<IEnvelope^>();
			for each (Rectangle ^r in clipRects)
			{
				result->Add(PixelToProj(self, r));
			}
			return result;
		}

		System::Drawing::Point ^ProjEM::ProjToPixel(IProj ^self, Coordinate ^location)
		{
			if (self->GeographicExtents->Width == 0 || self->GeographicExtents->Height == 0)
			{
				return System::Drawing::Point::Empty;
			}
			int x = Convert::ToInt32((location->X - self->GeographicExtents->Minimum.X) * (self->ImageRectangle->Width / self->GeographicExtents->Width));
			int y = Convert::ToInt32((self->GeographicExtents->Maximum.Y - location->Y) * (self->ImageRectangle->Height / self->GeographicExtents->Height));
			return gcnew System::Drawing::Point(x, y);
		}

		Rectangle ^ProjEM::ProjToPixel(IProj ^self, IEnvelope ^env)
		{
			Coordinate ^tl = gcnew Coordinate(env->Minimum.X, env->Maximum.Y);
			Coordinate ^br = gcnew Coordinate(env->Maximum.X, env->Minimum.Y);
			System::Drawing::Point ^topLeft = ProjToPixel(self, tl);
			System::Drawing::Point ^bottomRight = ProjToPixel(self, br);
			return gcnew Rectangle(topLeft->X, topLeft->Y, bottomRight->X - topLeft->X, bottomRight->Y - topLeft->Y);
		}

		List<Rectangle^> ^ProjEM::ProjToPixel(IProj ^self, List<IEnvelope^> ^regions)
		{
			List<Rectangle^> ^result = gcnew List<Rectangle^>();
			for each (IEnvelope ^region in regions)
			{
				if (region == nullptr)
				{
					continue;
				}
				result->Add(ProjToPixel(self, region));
			}
			return result;
		}

		double ProjEM::ProjToPixel(IProj ^self, double distance)
		{
			return (distance * self->ImageRectangle->Width / self->GeographicExtents->Width);
		}
	}
}
