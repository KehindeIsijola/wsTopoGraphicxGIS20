using namespace System;

#include "RectangleIntersects.h"
#include "SegmentIntersectionTester.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
using namespace MapWindow::Geometries::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Predicate
				{

					bool RectangleIntersects::Intersects(Polygon ^rectangle, IGeometry ^b)
					{
						RectangleIntersects ^rp = gcnew RectangleIntersects(rectangle);
						return rp->Intersects(b);
					}

					RectangleIntersects::RectangleIntersects(IPolygon ^rectangle)
					{
						_rectangle = rectangle;
						_rectEnv = rectangle->EnvelopeInternal;
					}

					bool RectangleIntersects::Intersects(IGeometry ^geom)
					{
						if (!_rectEnv->Intersects(geom->EnvelopeInternal))
						{
							return false;
						}
						// test envelope relationships
						EnvelopeIntersectsVisitor ^visitor = gcnew EnvelopeIntersectsVisitor(_rectEnv);
						visitor->ApplyTo(geom);
						if (visitor->Intersects())
						{
							return true;
						}

						// test if any rectangle corner is contained in the target
						ContainsPointVisitor ^ecpVisitor = gcnew ContainsPointVisitor(_rectangle);
						ecpVisitor->ApplyTo(geom);
						if (ecpVisitor->ContainsPoint())
						{
							return true;
						}

						// test if any lines intersect
						LineIntersectsVisitor ^liVisitor = gcnew LineIntersectsVisitor(_rectangle);
						liVisitor->ApplyTo(geom);
						if (liVisitor->Intersects())
						{
							return true;
						}

						return false;
					}

					EnvelopeIntersectsVisitor::EnvelopeIntersectsVisitor(IEnvelope ^rectEnv)
					{
						_rectEnv = rectEnv;
					}

					bool EnvelopeIntersectsVisitor::Intersects()
					{
						return _intersects;
					}

					void EnvelopeIntersectsVisitor::Visit(IGeometry ^element)
					{
						IEnvelope ^elementEnv = element->EnvelopeInternal;
						// disjoint
						if (!_rectEnv->Intersects(elementEnv))
						{
							return;
						}
						// fully contained - must intersect
						if (_rectEnv->Contains(elementEnv))
						{
							_intersects = true;
							return;
						}
						/*
						* Since the envelopes intersect and the test element is connected,
						* if its envelope is completely bisected by an edge of the rectangle
						* the element and the rectangle must touch.
						* (Notice it is NOT possible to make this conclusion
						* if the test envelope is "on a corner" of the rectangle
						* envelope)
						*/
						if (elementEnv->Minimum.X >= _rectEnv->Minimum.X && elementEnv->Maximum.X <= _rectEnv->Maximum.X)
						{
							_intersects = true;
							return;
						}
						if (elementEnv->Minimum.Y >= _rectEnv->Minimum.Y && elementEnv->Maximum.Y <= _rectEnv->Maximum.Y)
						{
							_intersects = true;
							return;
						}
					}

					bool EnvelopeIntersectsVisitor::IsDone()
					{
						return _intersects;
					}

					ContainsPointVisitor::ContainsPointVisitor(IPolygon ^rectangle)
					{
						_rectSeq = rectangle->Shell.Coordinates;
						_rectEnv = rectangle->EnvelopeInternal;
					}

					bool ContainsPointVisitor::ContainsPoint()
					{
						return _containsPoint;
					}

					void ContainsPointVisitor::Visit(IGeometry ^geom)
					{
						if (!(dynamic_cast<Polygon^>(geom) != nullptr))
						{
							return;
						}
						IEnvelope ^elementEnv = geom->EnvelopeInternal;
						if (!_rectEnv->Intersects(elementEnv))
						{
							return;
						}
						// test each corner of rectangle for inclusion
						for (int i = 0; i < 4; i++)
						{
							Coordinate ^rectPt = _rectSeq[i];
							if (!elementEnv->Contains(rectPt))
							{
								continue;
							}
							// check rect point in poly (rect is known not to touch polygon at this point)
							if (!SimplePointInAreaLocator::ContainsPointInPolygon(rectPt, safe_cast<Polygon^>(geom)))
							{
								continue;
							}
							_containsPoint = true;
							return;
						}
					}

					bool ContainsPointVisitor::IsDone()
					{
						return _containsPoint == true;
					}

					LineIntersectsVisitor::LineIntersectsVisitor(IPolygon ^rectangle)
					{
						_rectangle = rectangle;
						_rectSeq = rectangle->Shell.Coordinates;
						_rectEnv = rectangle->EnvelopeInternal;
					}

					bool LineIntersectsVisitor::Intersects()
					{
						return _intersects;
					}

					void LineIntersectsVisitor::Visit(IGeometry ^geom)
					{
						IEnvelope ^elementEnv = geom->EnvelopeInternal;
						if (!_rectEnv->Intersects(elementEnv))
						{
							return;
						}
						// check if general relate algorithm should be used, since it's faster for large inputs
						if (geom->NumPoints > RectangleIntersects::MaximumScanSegmentCount)
						{

							_intersects = _rectangle->Relate(geom).IsIntersects();
							return;
						}
						ComputeSegmentIntersection(geom);
					}

					void LineIntersectsVisitor::ComputeSegmentIntersection(IGeometry ^geom)
					{
						// check segment intersection
						// get all lines from geom (e.g. if it's a multi-ring polygon)
						IList ^lines = LinearComponentExtracter::GetLines(geom);
						SegmentIntersectionTester ^si = gcnew SegmentIntersectionTester();
						bool hasIntersection = si->HasIntersectionWithLineStrings(_rectSeq, lines);
						if (hasIntersection)
						{
							_intersects = true;
							return;
						}
					}

					bool LineIntersectsVisitor::IsDone()
					{
						return _intersects == true;
					}
				}
			}
		}
	}
}
