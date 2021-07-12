#include "HotPixel.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{
				namespace Snapround
				{

					HotPixel::HotPixel(Coordinate ^pt, double scaleFactor, LineIntersector ^li)
					{
						originalPt = pt;
						this->pt = pt;
						this->scaleFactor = scaleFactor;
						this->li = li;
						if (scaleFactor != 1.0)
						{
							this->pt = gcnew Coordinate(Scale(pt->X), Scale(pt->Y));
							p0Scaled = gcnew Coordinate();
							p1Scaled = gcnew Coordinate();
						}
						InitCorners(this->pt);
					}

					Coordinate ^HotPixel::Coordinate::get()
					{
						return originalPt;
					}

					Envelope ^HotPixel::GetSafeEnvelope()
					{
						if (safeEnv == nullptr)
						{
							double safeTolerance = 0.75 / scaleFactor;
							safeEnv = gcnew Envelope(originalPt->X - safeTolerance, originalPt->X + safeTolerance, originalPt->Y - safeTolerance, originalPt->Y + safeTolerance);
						}
						return safeEnv;
					}

					void HotPixel::InitCorners(Coordinate ^pt)
					{
						double tolerance = 0.5;
						minx = pt->X - tolerance;
						maxx = pt->X + tolerance;
						miny = pt->Y - tolerance;
						maxy = pt->Y + tolerance;

						corner[0] = gcnew Coordinate(maxx, maxy);
						corner[1] = gcnew Coordinate(minx, maxy);
						corner[2] = gcnew Coordinate(minx, miny);
						corner[3] = gcnew Coordinate(maxx, miny);
					}

					double HotPixel::Scale(double val)
					{
						return safe_cast<double>(Math::Round(val * scaleFactor));
					}

					bool HotPixel::Intersects(Coordinate ^p0, Coordinate ^p1)
					{
						if (scaleFactor == 1.0)
						{
							return IntersectsScaled(p0, p1);
						}

						CopyScaled(p0, p0Scaled);
						CopyScaled(p1, p1Scaled);
						return IntersectsScaled(p0Scaled, p1Scaled);
					}

					void HotPixel::CopyScaled(Coordinate ^p, Coordinate ^pScaled)
					{
						pScaled->X = Scale(p->X);
						pScaled->Y = Scale(p->Y);
					}

					bool HotPixel::IntersectsScaled(Coordinate ^p0, Coordinate ^p1)
					{
						double segMinx = Math::Min(p0->X, p1->X);
						double segMaxx = Math::Max(p0->X, p1->X);
						double segMiny = Math::Min(p0->Y, p1->Y);
						double segMaxy = Math::Max(p0->Y, p1->Y);

						bool isOutsidePixelEnv = maxx < segMinx || minx > segMaxx || maxy < segMiny || miny > segMaxy;
						if (isOutsidePixelEnv)
						{
							return false;
						}
						bool intersects = IntersectsToleranceSquare(p0, p1);
						Assert::IsTrue(!(isOutsidePixelEnv && intersects), "Found bad envelope test");
						return intersects;
					}

					bool HotPixel::IntersectsToleranceSquare(Coordinate ^p0, Coordinate ^p1)
					{
						bool intersectsLeft = false;
						bool intersectsBottom = false;

						li->ComputeIntersection(p0, p1, corner[0], corner[1]);
						if (li->IsProper)
						{
							return true;
						}

						li->ComputeIntersection(p0, p1, corner[1], corner[2]);
						if (li->IsProper)
						{
							return true;
						}
						if (li->HasIntersection)
						{
							intersectsLeft = true;
						}

						li->ComputeIntersection(p0, p1, corner[2], corner[3]);
						if (li->IsProper)
						{
							return true;
						}
						if (li->HasIntersection)
						{
							intersectsBottom = true;
						}

						li->ComputeIntersection(p0, p1, corner[3], corner[0]);
						if (li->IsProper)
						{
							return true;
						}

						if (intersectsLeft && intersectsBottom)
						{
							return true;
						}

						if (p0->Equals(pt))
						{
							return true;
						}
						if (p1->Equals(pt))
						{
							return true;
						}

						return false;
					}

					bool HotPixel::IntersectsPixelClosure(Coordinate ^p0, Coordinate ^p1)
					{
						li->ComputeIntersection(p0, p1, corner[0], corner[1]);
						if (li->HasIntersection)
						{
							return true;
						}
						li->ComputeIntersection(p0, p1, corner[1], corner[2]);
						if (li->HasIntersection)
						{
							return true;
						}
						li->ComputeIntersection(p0, p1, corner[2], corner[3]);
						if (li->HasIntersection)
						{
							return true;
						}
						li->ComputeIntersection(p0, p1, corner[3], corner[0]);
						if (li->HasIntersection)
						{
							return true;
						}
						return false;
					}
				}
			}
		}
	}
}
