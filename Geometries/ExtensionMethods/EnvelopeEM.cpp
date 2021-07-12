#include "EnvelopeEM.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		double EnvelopeEM::Area(IEnvelope ^self)
		{
			if (self == nullptr)
			{
				return -1;
			}
			return self->Width * self->Height;
		}

		ILinearRing ^EnvelopeEM::Border(IEnvelope ^self)
		{
			if (self == nullptr)
			{
				return nullptr;
			}
			return self->ToLinearRing();
		}

		array<ILineSegment^> ^EnvelopeEM::BorderSegments(IEnvelope ^self)
		{

			array<ILineSegment^> ^result = gcnew array<ILineSegment^>(4);
			result[0] = self->TopBorder();
			result[1] = self->RightBorder();
			result[2] = self->BottomBorder();
			result[3] = self->LeftBorder();
			return result;

		}

		double EnvelopeEM::Bottom(IEnvelope ^self)
		{
			return self->Y - self->Height;
		}

		ILineSegment ^EnvelopeEM::BottomBorder(IEnvelope ^self)
		{
			return gcnew LineSegment(self->BottomRight(), self->BottomLeft());
		}

		Coordinate ^EnvelopeEM::BottomLeft(IEnvelope ^self)
		{
			return gcnew Coordinate(Left(self), Bottom(self));
		}

		Coordinate ^EnvelopeEM::BottomRight(IEnvelope ^self)
		{
			return gcnew Coordinate(Right(self), Bottom(self));
		}

		Coordinate ^EnvelopeEM::Center(IEnvelope ^self)
		{
			if (self == nullptr)
			{
				return nullptr;
			}
			if (self->IsNull)
			{
				return nullptr;
			}
			Coordinate ^result = gcnew Coordinate();
			for (int i = 0; i < self->NumOrdinates; i++)
			{
				result[i] = (self->Minimum[i] + self->Maximum[i]) / 2;
			}
			return result;
		}

		bool EnvelopeEM::Contains(IEnvelope ^self, Coordinate ^p)
		{
			if (self == nullptr)
			{
				return false;
			}
			if (self->IsNull)
			{
				return false;
			}
			int numDimensions = Math::Min(self->NumOrdinates, p->NumOrdinates);
			for (int i = 0; i < numDimensions; i++)
			{
				if (p[i] < self->Minimum[i] || p[i] > self->Maximum[i])
				{
					return false;
				}
			}
			return true;
		}

		bool EnvelopeEM::Contains(IEnvelope ^self, double x, double y)
		{
			return Contains(self, gcnew Coordinate(x, y));
		}

		bool EnvelopeEM::Contains(IEnvelope ^envelope, IEnvelope ^other)
		{
			if (envelope == nullptr || other == nullptr)
			{
				return false;
			}
			if (envelope->IsNull || other->IsNull)
			{
				return false;
			}
			int numOrds = Math::Min(envelope->NumOrdinates, other->NumOrdinates);
			for (int i = 0; i < numOrds; i++)
			{
				if (other->Minimum[i] < envelope->Minimum[i] || other->Maximum[i] > envelope->Maximum[i])
				{
					return false;
				}
			}
			return true;
		}

		double EnvelopeEM::Distance(IEnvelope ^self, IEnvelope ^other)
		{
			// because we are reading NumOrdinates, we need to do a null check first
			if (self == nullptr)
			{
				return -1;
			}
			if (other == nullptr)
			{
				return -1;
			}
			return doDistance(self, other, Math::Min(self->NumOrdinates, other->NumOrdinates));
		}

		double EnvelopeEM::Distance2D(IEnvelope ^self, IEnvelope ^other)
		{
			return doDistance(self, other, 2);
		}

		double EnvelopeEM::Distance3D(IEnvelope ^self, IEnvelope ^other)
		{
			return doDistance(self, other, 3);
		}

		double EnvelopeEM::doDistance(IEnvelope ^self, IEnvelope ^other, int numDimensions)
		{
			if (self == nullptr || other == nullptr)
			{
				return -1;
			}
			if (self->IsNull || other->IsNull)
			{
				return -1;
			}
			if (self->NumOrdinates < numDimensions && other->NumOrdinates < numDimensions)
			{
				throw gcnew InsufficientDimensionsException("both envelopes");
			}
			if (self->NumOrdinates < numDimensions)
			{
				throw gcnew InsufficientDimensionsException("this envelope"); // assuming used as an extension
			}
			if (self->NumOrdinates < numDimensions)
			{
				throw gcnew InsufficientDimensionsException("the other envelope");
			}
			if (self->Intersects(other))
			{
				return 0;
			}


			Coordinate ^c = gcnew Coordinate();

			for (int i = 0; i < c->NumOrdinates; i++)
			{
				if (self->Maximum[i] < other->Minimum[i])
				{
					c[i] = other->Minimum->X - self->Maximum->X;
				}
				if (self->Minimum[i] > other->Maximum[i])
				{
					c[i] = self->Minimum[i] - other->Minimum[i];
				}
			}

			double sumSquares = 0;
			for (int i = 0; i < numDimensions; i++)
			{
				sumSquares += c[i] * c[i];
				if (c[i] == 0)
				{
					return 0; // an extra check.  If any distance is zero, the distance is zero.
				}
			}

			return Math::Sqrt(sumSquares);
		}

		void EnvelopeEM::ExpandBy(IEnvelope ^self, double distance)
		{
			if (self == nullptr)
			{
				return;
			}
			int numDimensions = self->NumOrdinates;
			Coordinate ^min = self->Minimum;
			Coordinate ^max = self->Maximum;
			for (int i = 0; i < numDimensions; i++)
			{
				min[i] -= distance;
				max[i] += distance;
			}
			self->Init(min, max); // this is important in case negative values are used, and
			// the maximum is now the minimum etc.
		}

		void EnvelopeEM::ExpandBy(IEnvelope ^self, Coordinate ^distances)
		{
			if (self == nullptr)
			{
				return;
			}
			int numDimensions = Math::Min(self->NumOrdinates, distances->NumOrdinates);
			Coordinate ^min = self->Minimum;
			Coordinate ^max = self->Maximum;
			for (int i = 0; i < numDimensions; i++)
			{
				min[i] -= distances[i];
				max[i] += distances[i];
			}
			self->Init(min, max); // this is important in case negative values are used, and
								 // the maximum is now the minimum etc.
		}

		void EnvelopeEM::ExpandBy(IEnvelope ^self, double deltaX, double deltaY)
		{
			if (self == nullptr)
			{
				return;
			}
			Coordinate ^c = gcnew Coordinate(deltaX, deltaY);
			ExpandBy(self, c);
		}

		void EnvelopeEM::ExpandToInclude(IEnvelope ^self, Coordinate ^p)
		{
			if (self == nullptr)
			{
				return;
			}
			if (self->IsNull)
			{
				self->Init(p, p);
				return;
			}
			int numDimensions = Math::Min(self->NumOrdinates, p->NumOrdinates);
			Coordinate ^min = self->Minimum;
			Coordinate ^max = self->Maximum;
			for (int i = 0; i < numDimensions; i++)
			{
				if (p[i] < min[i])
				{
					min[i] = p[i];
				}
				if (p[i] > max[i])
				{
					max[i] = p[i];
				}
			}
			self->Init(min, max); // this is to ensure we don't break the min/max relationships.
		}

		void EnvelopeEM::ExpandToInclude(IEnvelope ^self, double x, double y)
		{
			ExpandToInclude(self, gcnew Coordinate(x, y));
		}

		void EnvelopeEM::ExpandToInclude(IEnvelope ^self, IEnvelope ^other)
		{
			if (self == nullptr)
			{
				return;
			}
			if (other == nullptr)
			{
				return;
			}
			if (other->IsNull)
			{
				return;
			}
			if (self->IsNull)
			{
				self->Init(other->Minimum, other->Maximum);
				return;
			}
			int numDimensions = Math::Min(self->NumOrdinates, other->NumOrdinates);

			Coordinate ^min = self->Minimum;
			Coordinate ^max = self->Maximum;
			for (int i = 0; i < numDimensions; i++)
			{
				if (other->Minimum[i] < min[i])
				{
					min[i] = other->Minimum[i];
				}
				if (other->Maximum[i] > max[i])
				{
					max[i] = other->Maximum[i];
				}
			}
			self->Init(min, max); // re-initialize to prevent sign errors and indicate a change.


		}

		ILineSegment ^EnvelopeEM::Intersection(IEnvelope ^self, ILineSegment ^segment)
		{
			if (self == nullptr)
			{
				return nullptr;
			}
			if (self->IsNull)
			{
				return nullptr;
			}
			if (segment == nullptr)
			{
				return nullptr;
			}
			// If the line segment is completely contained by this envelope, simply return the original.
			if (self->Contains(segment->P0) && self->Contains(segment->P1))
			{
				return segment;
			}
			int count = 0;
			array<Coordinate^> ^borderPoints = gcnew array<Coordinate^>(2);
			array<ILineSegment^> ^border = self->BorderSegments();
			for (int i = 0; i < 4; i++)
			{
				borderPoints[count] = border[i]->Intersection(segment);
				if (borderPoints[count] != nullptr)
				{
					count++;
				}
			}

			// If there are two intersections, the line crosses this envelope
			if (count == 2)
			{
				Vector ^v = gcnew Vector(segment->P0, segment->P1);
				Vector ^t = gcnew Vector(borderPoints[0], borderPoints[1]);
				return t->Dot(v) < 0 ? gcnew LineSegment(borderPoints[1], borderPoints[0]) : gcnew LineSegment(borderPoints[0], borderPoints[1]);
			}

			// if there is only one intersection, we probably have one point contained and one point not-contained
			if (count == 1)
			{
				if (self->Contains(segment->P0))
				{
					// P1 got cropped, so make a line from p0 to the cropped point
					return gcnew LineSegment(segment->P0, borderPoints[0]);
				}
				return self->Contains(segment->P1) ? gcnew LineSegment(borderPoints[0], segment->P1) : gcnew LineSegment(borderPoints[0], borderPoints[0]);
			}


			return nullptr;
		}

		IEnvelope ^EnvelopeEM::Intersection(IEnvelope ^self, IEnvelope ^env)
		{
			if (self->IsNull || env->IsNull || !self->Intersects(env))
			{
				return gcnew Envelope();
			}

			IEnvelope ^bigDimension;
			IEnvelope ^smallDimension;
			if (env->NumOrdinates > self->NumOrdinates)
			{
				bigDimension = env;
				smallDimension = self;
			}
			else
			{
				bigDimension = self;
				smallDimension = env;
			}
			Coordinate ^min = bigDimension->Minimum->Copy();
			Coordinate ^max = bigDimension->Maximum->Copy();
			for (int i = 0; i < smallDimension->NumOrdinates; i++)
			{
				if (smallDimension->Minimum[i] > min[i])
				{
					min[i] = smallDimension->Minimum[i];
				}
				if (smallDimension->Maximum[i] < max[i])
				{
					max[i] = smallDimension->Maximum[i];
				}
			}
			return gcnew Envelope(min, max);
		}

		IBasicGeometry ^EnvelopeEM::Intersection(IEnvelope ^self, IBasicGeometry ^geom)
		{
			if (self == nullptr || geom == nullptr)
			{
				return nullptr;
			}
			if (self->IsNull)
			{
				return nullptr;
			}
			IEnvelope ^env = geom->Envelope;
			if (env->Intersects(self) == false)
			{
				return nullptr;
			}
			if (self->Contains(env))
			{
				return geom;
			}
			IGeometry ^g = Geometry::FromBasicGeometry(geom);
			return g->Intersection(self->ToPolygon());

		}

		bool EnvelopeEM::Intersects(IEnvelope ^self, Coordinate ^p)
		{
			if (self == nullptr || p == nullptr)
			{
				return false;
			}
			if (self->IsNull)
			{
				return false;
			}
			// A 2D envelope only tests in 2D, even if the point is 3d.
			// A 2D point can only be tested in 2D, even if the envelope is a cube.
			int numDimensions = Math::Min(self->NumOrdinates, p->NumOrdinates);

			for (int i = 0; i < numDimensions; i++)
			{
				if (p[i] < self->Minimum[i] || p[i] > self->Maximum[i])
				{
					return false;
				}
			}
			return true;
		}

		bool EnvelopeEM::Intersects(IEnvelope ^self, double x, double y)
		{
			return Intersects(self, gcnew Coordinate(x, y));
		}

		bool EnvelopeEM::Intersects(IEnvelope ^self, ILineSegment ^segment)
		{
			if (self->Intersection(segment) != nullptr)
			{
				return true;
			}
			return false;
		}

		bool EnvelopeEM::Intersects(IEnvelope ^self, IEnvelope ^other)
		{
			if (self == nullptr || other == nullptr)
			{
				return false;
			}
			if (self->IsNull || other->IsNull)
			{
				return false;
			}
			int numDimensions = Math::Min(self->NumOrdinates, other->NumOrdinates);
			for (int i = 0; i < numDimensions; i++)
			{
				if (other->Minimum[i] > self->Maximum[i] || other->Maximum[i] < self->Minimum[i])
				{
					return false;
				}
			}
			return true;
		}

		double EnvelopeEM::Left(IEnvelope ^self)
		{
			return self->X;
		}

		ILineSegment ^EnvelopeEM::LeftBorder(IEnvelope ^self)
		{
			return gcnew LineSegment(BottomLeft(self), TopLeft(self));
		}

		bool EnvelopeEM::Overlaps(IEnvelope ^self, IEnvelope ^other)
		{
			if (self->Intersects(other) == false)
			{
				return false;
			}
			if (self->Contains(other))
			{
				return false;
			}
			if (other->Contains(self))
			{
				return false;
			}
			return true;
		}

		bool EnvelopeEM::Overlaps(IEnvelope ^self, Coordinate ^p)
		{
			return self->Intersects(p);
		}

		bool EnvelopeEM::Overlaps(IEnvelope ^self, double x, double y)
		{
			return self->Intersects(gcnew Coordinate(x, y));
		}

		double EnvelopeEM::Right(IEnvelope ^self)
		{
			return self->X + self->Width;
		}

		ILineSegment ^EnvelopeEM::RightBorder(IEnvelope ^self)
		{
			if (self == nullptr)
			{
				return nullptr;
			}
			return gcnew LineSegment(self->TopRight(), self->BottomRight());
		}

		void EnvelopeEM::SetCenter(IEnvelope ^self, Coordinate ^center)
		{
			SetCenter(self, center, nullptr);
		}

		void EnvelopeEM::SetCenter(IEnvelope ^self, double width, double height)
		{
			SetCenter(self, nullptr, gcnew Coordinate(width, height));
		}

		void EnvelopeEM::SetCenter(IEnvelope ^self, Coordinate ^center, double width, double height)
		{
			Coordinate ^size = gcnew Coordinate(width, height);
			SetCenter(self, center, size);
		}

		void EnvelopeEM::SetCenter(IEnvelope ^self, Coordinate ^center, Coordinate ^size)
		{
			int centerDimensions = 0;
			int sizeDimensions = 0;

			if (self == nullptr)
			{
				return;
			}
			if (center != nullptr)
			{
				centerDimensions = center->NumOrdinates;
			}
			if (size != nullptr)
			{
				sizeDimensions = size->NumOrdinates;
			}
			int numDimensionsCenterAndSize = Math::Min(centerDimensions, sizeDimensions);

			int numDimensions = Math::Max(self->NumOrdinates, numDimensionsCenterAndSize);
			Coordinate ^min = gcnew Coordinate();
			Coordinate ^max = gcnew Coordinate();
			for (int i = 0; i < numDimensions; i++)
			{
				if (centerDimensions > i && sizeDimensions > i)
				{
					// we have completely new information for this dimension
					if (center != nullptr)
					{
						if (size != nullptr)
						{
							min[i] = center[i] - size[i] / 2;
							max[i] = center[i] + size[i] / 2;
						}
					}
				}
				if (centerDimensions <= i && sizeDimensions <= i)
				{
					// we have no new information at all, so just use the existing envelope
					min[i] = self->Minimum[i];
					max[i] = self->Maximum[i];
				}
				if (centerDimensions > i && sizeDimensions <= i)
				{
					// We have a center specified in this dimension, but not a size, so keep the old size
					double oldSize = self->Maximum[i] - self->Minimum[i];
					if (center != nullptr)
					{
						min[i] = center[i] - oldSize / 2;
						max[i] = center[i] + oldSize / 2;
					}
				}
				if (centerDimensions <= i && sizeDimensions > i)
				{
					// We have a size specified in this dimension, but not any center information, so use the old center.
					double oldCenter = (self->Minimum[i] + self->Maximum[i]) / 2;
					if (size != nullptr)
					{
						min[i] = oldCenter - size[i];
						max[i] = oldCenter + size[i];
					}
				}
			}
			self->Init(min, max);

		}

		void EnvelopeEM::SetExtents(IEnvelope ^self, double minX, double minY, double minZ, double maxX, double maxY, double maxZ)
		{
			if (self == nullptr)
			{
				return;
			}
			Coordinate ^min = gcnew Coordinate(minX, minY, minZ);
			Coordinate ^max = gcnew Coordinate(maxX, maxY, maxZ);
			self->Init(min, max);
		}

		void EnvelopeEM::SetExtents(IEnvelope ^self, double minX, double minY, double maxX, double maxY)
		{
			if (self == nullptr)
			{
				return;
			}
			Coordinate ^min = gcnew Coordinate(minX, minY);
			Coordinate ^max = gcnew Coordinate(maxX, maxY);
			self->Init(min, max);
		}

		double EnvelopeEM::Top(IEnvelope ^self)
		{
			return self->Y;
		}

		System::Drawing::RectangleF ^EnvelopeEM::ToRectangleF(IEnvelope ^self)
		{
			if (self == nullptr || self->IsNull)
			{
				return System::Drawing::RectangleF::Empty;
			}

			System::Drawing::RectangleF ^result = gcnew System::Drawing::RectangleF();
			result->X = Convert::ToSingle(self->Minimum->X);
			result->Y = Convert::ToSingle(self->Minimum->Y);
			result->Width = Convert::ToSingle(self->Maximum->X - self->Minimum->X);
			result->Height = Convert::ToSingle(self->Maximum->Y - self->Minimum->Y);
			return result;

		}

		void EnvelopeEM::Translate(IEnvelope ^self, double shiftX, double shiftY)
		{
			Translate(self, gcnew Coordinate(shiftX, shiftY));
		}

		void EnvelopeEM::Translate(IEnvelope ^self, Coordinate ^shift)
		{
			if (self == nullptr)
			{
				return;
			}
			if (self->IsNull)
			{
				return;
			}
			if (shift == nullptr)
			{
				return;
			}
			Coordinate ^min = self->Minimum;
			Coordinate ^max = self->Maximum;
			int numDimensions = Math::Min(self->NumOrdinates, shift->NumOrdinates);
			for (int i = 0; i < numDimensions; i++)
			{
				min[i] += shift[i];
				max[i] += shift[i];
			}
			self->Init(min, max);
		}

		ILinearRing ^EnvelopeEM::ToLinearRing(IEnvelope ^self)
		{
			// Holes are counter clockwise, so this should create
			// a clockwise linear ring.
			CoordinateListSequence ^coords = gcnew CoordinateListSequence();
			coords->Add(self->TopLeft());
			coords->Add(self->TopRight());
			coords->Add(self->BottomRight());
			coords->Add(self->BottomLeft());
			coords->Add(self->TopLeft()); // close the polygon
			return gcnew LinearRing(coords);
		}

		ILineSegment ^EnvelopeEM::TopBorder(IEnvelope ^self)
		{
			return gcnew LineSegment(TopLeft(self), TopRight(self));
		}

		Coordinate ^EnvelopeEM::TopLeft(IEnvelope ^self)
		{
			return gcnew Coordinate(self->Minimum->X, self->Maximum->Y);
		}

		IPolygon ^EnvelopeEM::ToPolygon(IEnvelope ^self)
		{
			return gcnew Polygon(ToLinearRing(self));
		}

		Coordinate ^EnvelopeEM::TopRight(IEnvelope ^self)
		{
			return gcnew Coordinate(self->Maximum->X, self->Maximum->Y);
		}

		IEnvelope ^EnvelopeEM::Union(IEnvelope ^self, Coordinate ^coord)
		{
			IEnvelope ^env = self->Copy();
			env->ExpandToInclude(coord);
			return env;
		}

		IEnvelope ^EnvelopeEM::Union(IEnvelope ^self, IEnvelope ^box)
		{
			if (box == nullptr)
			{
				return self->Copy();
			}
			if (box->IsNull)
			{
				return self->Copy();
			}
			if (self == nullptr)
			{
				return box->Copy();
			}
			if (self->IsNull)
			{
				return box->Copy();
			}
			IEnvelope ^result = self->Copy();
			result->ExpandToInclude(box);
			return result;

		}

		void EnvelopeEM::Zoom(IEnvelope ^self, double percent)
		{
			if (self == nullptr)
			{
				return;
			}
			if (self->IsNull)
			{
				return;
			}
			double ratio = percent / 100;
			Coordinate ^size = gcnew Coordinate();
			for (int i = 0; i < self->NumOrdinates; i++)
			{
				double oldSize = self->Maximum[i] - self->Minimum[i];
				size[i] = oldSize + ratio * oldSize;
			}
			SetCenter(self, self->Center(), size);
		}
	}
}
