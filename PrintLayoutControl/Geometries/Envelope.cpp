#include "Envelope.h"

using namespace System;
using namespace System::ComponentModel;
//using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		void Envelope::DoInit()
		{
			_min = gcnew Coordinate(0, 0);
			_max = gcnew Coordinate(-1,-1);
		}

		void Envelope::DoInit(Coordinate ^min, Coordinate ^max)
		{
			_min = min;
			_max = max;
		}

		Envelope::Envelope()
		{
			DoInit();
		}

		Envelope::Envelope(double x1, double x2, double y1, double y2)
		{
			Coordinate ^min = gcnew Coordinate(Math::Min(x1, x2), Math::Min(y1, y2));
			Coordinate ^max = gcnew Coordinate(Math::Max(x1, x2), Math::Max(y1, y2));
			DoInit(min, max);
		}

		Envelope::Envelope(double x1, double x2, double y1, double y2, double z1, double z2)
		{
			Coordinate ^min = gcnew Coordinate(Math::Min(x1, x2), Math::Min(y1, y2), Math::Min(z1, z2));
			Coordinate ^max = gcnew Coordinate(Math::Max(x1, x2), Math::Max(y1, y2), Math::Max(z1, z2));
			DoInit(min, max);
		}

		Envelope::Envelope(Envelope ^inEnvelope)
		{
			Coordinate ^min = inEnvelope->Minimum;
			Coordinate ^max = inEnvelope->Maximum;
			DoInit(min, max);
		}

		Envelope::Envelope(Coordinate ^p1, Coordinate ^p2)
		{
			if (p1 == nullptr || p2 == nullptr)
			{
				return;
			}
			int numDimensions = Math::Min(p1->NumOrdinates, p2->NumOrdinates);
			_min = gcnew Coordinate();
			_max = gcnew Coordinate();
			for (int i = 0; i < numDimensions; i++)
			{
				_min[i] = Math::Min(p1[i], p2[i]);
				_max[i] = Math::Max(p1[i], p2[i]);
			}
			_min->M = Math::Min(p1->M, p2->M);
			_max->M = Math::Min(p1->M, p2->M);
		}

		Envelope::Envelope(Coordinate ^p)
		{
			DoInit(p, p->Clone);
		}

		Envelope::Envelope(array<double> ^extents, double mMin, double mMax)
		{
			_min = gcnew Coordinate();
			_max = gcnew Coordinate();
			for (int ordinate = 0; ordinate < extents->Length / 2; ordinate++)
			{
				_min[ordinate] = extents[ordinate * 2];
				_max[ordinate] = extents[ordinate * 2 + 1];
			}
			_min->M = mMin;
			_max->M = mMax;
		}

		Envelope::Envelope(array<double> ^extents) : Envelope(extents, 0,0)
		{

		}

		void Envelope::Init()
		{
			SetToNull();
		}

		void Envelope::Init(double x1, double x2, double y1, double y2)
		{
			_min = gcnew Coordinate(); // 2 ordinates, x & y
			_max = gcnew Coordinate();
			_min->X = Math::Min(x1, x2);
			_max->X = Math::Max(x1, x2);
			_min->Y = Math::Min(y1, y2);
			_max->Y = Math::Max(y1, y2);
			OnEnvelopeChanged();
		}

		void Envelope::Init(double x1, double x2, double y1, double y2, double z1, double z2)
		{
			_min = gcnew Coordinate(); // 3 ordinates, x & y & z
			_max = gcnew Coordinate();
			_min->X = Math::Min(x1, x2);
			_max->X = Math::Max(x1, x2);
			_min->Y = Math::Min(y1, y2);
			_max->Y = Math::Max(y1, y2);
			_max->Z = Math::Max(z1, z2);
			_min->Z = Math::Min(z1, z2);
			OnEnvelopeChanged();
		}

		void Envelope::Init(Coordinate ^p1, Coordinate ^p2)
		{
			// ensure the number of ordinates match.
			if (p1 == nullptr && p2 == nullptr)
			{
				Init();
				return;
			}
			if (p1 == nullptr)
			{
				Init(p2, p2);
				return;
			}
			if (p2 == nullptr)
			{
				Init(p1, p1);
				return;
			}
			int numDimensions = Math::Min(p1->NumOrdinates, p2->NumOrdinates);
			_min = gcnew Coordinate();
			_max = gcnew Coordinate();
			for (int i = 0; i < numDimensions; i++)
			{
				_min[i] = Math::Min(p1[i], p2[i]);
				_max[i] = Math::Max(p1[i], p2[i]);
			}
			_min->M = Math::Min(p1->M, p2->M);
			_max->M = Math::Min(p1->M, p2->M);
			OnEnvelopeChanged();
		}

		void Envelope::Init(Coordinate ^p)
		{
			if (p == nullptr)
			{
				Init();
				return;
			}
			_min = p->Copy();
			_max = p->Copy();
			OnEnvelopeChanged();
		}

		void Envelope::Init(IEnvelope ^env)
		{
			if (env->Maximum == nullptr || env->Minimum == nullptr)
			{
				Init();
			}
			if (env->Maximum != nullptr)
			{
				_max = env->Maximum->Copy();
			}
			if (env->Minimum != nullptr)
			{
				_min = env->Minimum->Copy();
			}
			OnEnvelopeChanged();
		}

		Object ^Envelope::Clone()
		{
			return Copy();
		}

		Envelope ^Envelope::Copy()
		{
			if (IsNull)
			{
				return gcnew Envelope();
			}
			return gcnew Envelope(_min, _max);
		}

		Envelope ^Envelope::Envelope_Copy()
		{
			return Copy();
		}

		bool Envelope::Intersects(Coordinate ^p1, Coordinate ^p2, Coordinate ^q)
		{
			Envelope ^env = gcnew Envelope(p1, p2);
			return env->Intersects(q);
		}

		bool Envelope::Intersects(Coordinate ^p1, Coordinate ^p2, Coordinate ^q1, Coordinate ^q2)
		{
			Envelope ^a = gcnew Envelope(p1, p2);
			Envelope ^b = gcnew Envelope(q1, q2);
			return a->Intersects(b);
		}


			double Envelope::Area(Envelope ^self)
			{
				if (self == nullptr)
				{
					return -1;
				}
				return self->Width * self->Height;
			}

			ILinearRing ^Envelope::Border(Envelope ^self)
			{
				if (self == nullptr)
				{
					return nullptr;
				}
				return self->ToLinearRing();
			}

			array<ILineSegment^> ^Envelope::BorderSegments(Envelope ^self)
			{

				array<ILineSegment^> ^result = gcnew array<ILineSegment^>(4);
				result[0] = self->TopBorder();
				result[1] = self->RightBorder();
				result[2] = self->BottomBorder();
				result[3] = self->LeftBorder();
				return result;

			}
			
			Coordinate ^Envelope::BottomLeft(Envelope ^self)
			{
				return gcnew Coordinate(Left(self), Bottom(self));
			}

			Coordinate ^Envelope::BottomRight(Envelope ^self)
			{
				return gcnew Coordinate(Right(self), Bottom(self));
			}

			Coordinate ^Envelope::Center(Envelope ^self)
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

			double Envelope::Bottom(Envelope ^self)
			{
				return self->Y - self->Height;
			}

			LineSegment ^Envelope::BottomBorder(Envelope ^self)
			{
				return gcnew LineSegment(self->BottomRight(), self->BottomLeft());
			}


			bool Envelope::Contains(Envelope ^self, Coordinate ^p)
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

			bool Envelope::Contains(Envelope ^self, double x, double y)
			{
				return Contains(self, gcnew Coordinate(x, y));
			}

			bool Envelope::Contains(Envelope ^other)
			{
				if (other == nullptr)
				{
					return false;
				}
				if (other->IsNull)
				{
					return false;
				}
				int numOrds = Math::Min(this->NumOrdinates, other->NumOrdinates);
				for (int i = 0; i < numOrds; i++)
				{
					if (other->Minimum[i] < this->Minimum[i] || other->Maximum[i] > this->Maximum[i])
					{
						return false;
					}
				}
				return true;
			}

			bool Envelope::Contains(Envelope ^envelope, Envelope ^other)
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

			double Envelope::Distance(Envelope ^self, Envelope ^other)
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

			double Envelope::Distance2D(Envelope ^self, Envelope ^other)
			{
				return doDistance(self, other, 2);
			}

			double Envelope::Distance3D(Envelope ^self, Envelope ^other)
			{
				return doDistance(self, other, 3);
			}

			double Envelope::doDistance(Envelope ^self, Envelope ^other, int numDimensions)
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
				if (Intersects(self, other))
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

			void Envelope::ExpandBy(Envelope ^self, double distance)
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

			void Envelope::ExpandBy(Envelope ^self, Coordinate ^distances)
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

			void Envelope::ExpandBy(Envelope ^self, double deltaX, double deltaY)
			{
				if (self == nullptr)
				{
					return;
				}
				Coordinate ^c = gcnew Coordinate(deltaX, deltaY);
				ExpandBy(self, c);
			}

			void Envelope::ExpandToInclude(Envelope ^self, Coordinate ^p)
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

			void Envelope::ExpandToInclude(Envelope ^self, double x, double y)
			{
				ExpandToInclude(self, gcnew Coordinate(x, y));
			}

			void Envelope::ExpandToInclude(Envelope ^self, Envelope ^other)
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

			ILineSegment ^Envelope::Intersection(Envelope ^self, ILineSegment ^segment)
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

			Envelope ^Envelope::Intersection(Envelope ^self, Envelope ^env)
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

			IBasicGeometry ^Envelope::Intersection(Envelope ^self, IBasicGeometry ^geom)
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

			bool Envelope::Intersects(Envelope ^self, Coordinate ^p)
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

			bool Envelope::Intersects(Envelope ^self, double x, double y)
			{
				return Intersects(self, gcnew Coordinate(x, y));
			}

			bool Envelope::Intersects(Envelope ^self, ILineSegment ^segment)
			{
				if (self->Intersection(segment) != nullptr)
				{
					return true;
				}
				return false;
			}

			bool Envelope::Intersects(Envelope ^other)
			{
				if (other == nullptr)
				{
					return false;
				}
				if (other->IsNull)
				{
					return false;
				}
				int numDimensions = Math::Min(this->NumOrdinates, other->NumOrdinates);
				for (int i = 0; i < numDimensions; i++)
				{
					if (other->Minimum[i] > this->Maximum[i] || other->Maximum[i] < this->Minimum[i])
					{
						return false;
					}
				}
				return true;
			}

			bool Envelope::Intersects(Envelope ^self, Envelope ^other)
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

			double Envelope::Left(Envelope ^self)
			{
				return self->X;
			}

			LineSegment ^Envelope::LeftBorder(Envelope ^self)
			{
				return gcnew LineSegment(BottomLeft(self), TopLeft(self));
			}

			bool Envelope::Overlaps(Envelope ^other)
			{
				if (this->Intersects(other) == false)
				{
					return false;
				}
				if (this->Contains(other))
				{
					return false;
				}
				return true;
			}

			bool Envelope::Overlaps(Envelope ^self, Envelope ^other)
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

			bool Envelope::Overlaps(Envelope ^self, Coordinate ^p)
			{
				return self->Intersects(p);
			}

			bool Envelope::Overlaps(Envelope ^self, double x, double y)
			{
				return self->Intersects(gcnew Coordinate(x, y));
			}

			double Envelope::Right(Envelope ^self)
			{
				return self->X + self->Width;
			}

			ILineSegment ^Envelope::RightBorder(Envelope ^self)
			{
				if (self == nullptr)
				{
					return nullptr;
				}
				return gcnew LineSegment(self->TopRight(), self->BottomRight());
			}

			void Envelope::SetCenter(Envelope ^self, Coordinate ^center)
			{
				SetCenter(self, center, nullptr);
			}

			void Envelope::SetCenter(Envelope ^self, double width, double height)
			{
				SetCenter(self, nullptr, gcnew Coordinate(width, height));
			}

			void Envelope::SetCenter(Envelope ^self, Coordinate ^center, double width, double height)
			{
				Coordinate ^size = gcnew Coordinate(width, height);
				SetCenter(self, center, size);
			}

			void Envelope::SetCenter(Envelope ^self, Coordinate ^center, Coordinate ^size)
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

			void Envelope::SetExtents(Envelope ^self, double minX, double minY, double minZ, double maxX, double maxY, double maxZ)
			{
				if (self == nullptr)
				{
					return;
				}
				Coordinate ^min = gcnew Coordinate(minX, minY, minZ);
				Coordinate ^max = gcnew Coordinate(maxX, maxY, maxZ);
				self->Init(min, max);
			}

			void Envelope::SetExtents(Envelope ^self, double minX, double minY, double maxX, double maxY)
			{
				if (self == nullptr)
				{
					return;
				}
				Coordinate ^min = gcnew Coordinate(minX, minY);
				Coordinate ^max = gcnew Coordinate(maxX, maxY);
				self->Init(min, max);
			}

			double Envelope::Top(Envelope ^self)
			{
				return self->Y;
			}

			System::Drawing::RectangleF ^Envelope::ToRectangleF(Envelope ^self)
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

			void Envelope::Translate(Envelope ^self, double shiftX, double shiftY)
			{
				Translate(self, gcnew Coordinate(shiftX, shiftY));
			}

			void Envelope::Translate(Envelope ^self, Coordinate ^shift)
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

			ILinearRing ^Envelope::ToLinearRing(Envelope ^self)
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

			ILineSegment ^Envelope::TopBorder(Envelope ^self)
			{
				return gcnew LineSegment(TopLeft(self), TopRight(self));
			}

			Coordinate ^Envelope::TopLeft(Envelope ^self)
			{
				return gcnew Coordinate(self->Minimum->X, self->Maximum->Y);
			}

			IPolygon ^Envelope::ToPolygon(Envelope ^self)
			{
				return gcnew Polygon(ToLinearRing(self));
			}

			Coordinate ^Envelope::TopRight(Envelope ^self)
			{
				return gcnew Coordinate(self->Maximum->X, self->Maximum->Y);
			}

			Envelope ^Envelope::Union(Envelope ^self, Coordinate ^coord)
			{
				IEnvelope ^env = self->Copy();
				env->ExpandToInclude(coord);
				return env;
			}

			Envelope ^Envelope::Union(Envelope ^self, Envelope ^box)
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

			void Envelope::Zoom(Envelope ^self, double percent)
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

		void Envelope::SetToNull()
		{
			_min = gcnew Coordinate();
			_max = gcnew Coordinate();
			for (int i = 0; i < NumOrdinates; i++)
			{
				_min[i] = 0;
				_max[i] = -1;
			}
			OnEnvelopeChanged();
		}

		Coordinate ^Envelope::Minimum::get()
		{
			return _min;
		}

		Coordinate ^Envelope::Maximum::get()
		{
			return _max;
		}

		int Envelope::NumOrdinates::get()
		{
			return _min->NumOrdinates;
		}

		bool Envelope::IsNull::get()
		{
			if (_max == nullptr || _min == nullptr)
			{
				return true;
			}
			return _max->X < _min->X;
		}

		GeometryTypes Envelope::GeometryType::get()
		{
			return GeometryTypes::Envelope;
		}

		double Envelope::Height::get()
		{
			if (IsNull)
			{
				return 0;
			}
			return Maximum->Y - Minimum->Y;
		}

		void Envelope::Height::set(double value)
		{
			double h = Math::Abs(value);
			_max->Y = _min->Y + h;
			OnEnvelopeChanged();
		}

		double Envelope::Width::get()
		{
			if (IsNull)
			{
				return 0;
			}
			return _max->X - _min->X;
		}

		void Envelope::Width::set(double value)
		{
			_max->X = value + _min->X;
			OnEnvelopeChanged();
		}

		double Envelope::X::get()
		{
			return _min->X;
		}

		void Envelope::X::set(double value)
		{
			double width = Width;
			_min->X = value;
			_max->X = value + width;
		}

		double Envelope::Y::get()
		{
			return _max->Y;
		}

		void Envelope::Y::set(double value)
		{
			double height = Height;
			_max->Y = value;
			_min->Y = value - height;
		}

		String ^Envelope::BoundsX::get()
		{
			return _min->X + " - " + _max->X;
		}

		String ^Envelope::BoundsY::get()
		{
			return _min->Y + " - " + _max->Y;
		}

		String ^Envelope::ToString()
		{
			String ^result = "Env[";
			for (int i = 0; i < NumOrdinates; i++)
			{
				if (i > 0)
				{
					result += ", ";
				}
				result += Minimum[i] + " : " + Maximum[i];
			}
			return result;
		}

		void Envelope::OnEnvelopeChanged()
		{
			if (EnvelopeChanged == nullptr)
			{
				return;
			}
			EnvelopeChanged(this, gcnew EventArgs());
		}
	}
}
