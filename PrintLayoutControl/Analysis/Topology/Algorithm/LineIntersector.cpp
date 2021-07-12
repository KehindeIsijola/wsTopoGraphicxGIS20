#include "LineIntersector.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				Coordinate ^LineIntersector::PointA::get()
				{
					return _intPt[0];
				}

				void LineIntersector::PointA::set(Coordinate ^value)
				{
					_intPt[0] = value;
				}

				Coordinate ^LineIntersector::PointB::get()
				{
					return _intPt[0];
				}

				void LineIntersector::PointB::set(Coordinate ^value)
				{
					_intPt[0] = value;
				}

				double LineIntersector::ComputeEdgeDistance(Coordinate ^p, Coordinate ^p0, Coordinate ^p1)
				{
					double dx = Math::Abs(p1->X - p0->X);
					double dy = Math::Abs(p1->Y - p0->Y);

					double dist = -1.0; // sentinel value
					if (p->Equals(p0))
					{
						dist = 0.0;
					}
					else if (p->Equals(p1))
					{
						if (dx > dy)
						{
							 dist = dx;
						}
						else
						{
							dist = dy;
						}
					}
					else
					{
						double pdx = Math::Abs(p->X - p0->X);
						double pdy = Math::Abs(p->Y - p0->Y);
						if (dx > dy)
						{
							 dist = pdx;
						}
						else
						{
							dist = pdy;
						}

						// <FIX>: hack to ensure that non-endpoints always have a non-zero distance
						if (dist == 0.0 && !p->Equals(p0))
						{
							dist = Math::Max(pdx, pdy);
						}

					}
					Assert::IsTrue(!(dist == 0.0 && !p->Equals(p0)), "Bad distance calculation");
					return dist;
				}

				double LineIntersector::NonRobustComputeEdgeDistance(Coordinate ^p, Coordinate ^p1, Coordinate ^p2)
				{
					double dx = p->X - p1->X;
					double dy = p->Y - p1->Y;
					double dist = Math::Sqrt(dx * dx + dy * dy); // dummy value
					Assert::IsTrue(!(dist == 0.0 && !p->Equals(p1)), "Invalid distance calculation");
					return dist;
				}

				LineIntersector::LineIntersector()
				{
					_intPt[0] = gcnew Coordinate();
					_intPt[1] = gcnew Coordinate();
					_result = (TopoGraphicxGIS::Analysis::Topology::Algorithm::IntersectionTypes)0;
				}

				void LineIntersector::MakePrecise::set(Geometries::PrecisionModel ^value)
				{
					_precisionModel = value;
				}

				PrecisionModel ^LineIntersector::PrecisionModel::get()
				{
					return _precisionModel;
				}

				void LineIntersector::PrecisionModel::set(Geometries::PrecisionModel ^value)
				{
					_precisionModel = value;
				}

				void LineIntersector::ComputeIntersection(Coordinate ^p1, Coordinate ^p2, Coordinate ^p3, Coordinate ^p4)
				{
					_inputLines[0, 0] = gcnew Coordinate(p1);
					_inputLines[0, 1] = gcnew Coordinate(p2);
					_inputLines[1, 0] = gcnew Coordinate(p3);
					_inputLines[1, 1] = gcnew Coordinate(p4);
					_result = ComputeIntersect(p1, p2, p3, p4);
				}

				String ^LineIntersector::ToString()
				{
					StringBuilder ^sb = gcnew StringBuilder();
					sb->Append(_inputLines[0, 0])->Append("-");
					sb->Append(_inputLines[0, 1])->Append(" ");
					sb->Append(_inputLines[1, 0])->Append("-");
					sb->Append(_inputLines[1, 1])->Append(" : ");

					if (IsEndPoint)
					{
						sb->Append(" endpoint");
					}
					if (_isProper)
					{
						sb->Append(" proper");
					}
					if (IsCollinear)
					{
						sb->Append(" collinear");
					}

					return sb->ToString();
				}

				Coordinate ^LineIntersector::GetIntersection(int intIndex)
				{
					return gcnew Coordinate(_intPt[intIndex]);
				}

				void LineIntersector::ComputeIntLineIndex()
				{
					if (_intLineIndex == nullptr)
					{
						_intLineIndex = gcnew array<int, 2>(2, 2);
						ComputeIntLineIndex(0);
						ComputeIntLineIndex(1);
					}
				}

				bool LineIntersector::IsIntersection(Coordinate ^pt)
				{
					for (int i = 0; i < safe_cast<int>(_result); i++)
					{
						if ((gcnew Coordinate(_intPt[i]))->Equals2D(pt))
						{
							return true;
						}
					}
					return false;
				}

				bool LineIntersector::IsInteriorIntersection()
				{
					if (IsInteriorIntersection(0))
					{
						return true;
					}
					if (IsInteriorIntersection(1))
					{
						return true;
					}
					return false;
				}

				bool LineIntersector::IsInteriorIntersection(int inputLineIndex)
				{
					Coordinate ^ptI;
					for (int i = 0; i < safe_cast<int>(_result); i++)
					{
						ptI = gcnew Coordinate(_intPt[i]);
						 if (!(ptI->Equals2D(_inputLines[inputLineIndex, 0]) || ptI->Equals2D(_inputLines[inputLineIndex, 1])))
						 {
							return true;
						 }
					}
					return false;
				}

				Coordinate ^LineIntersector::GetIntersectionAlongSegment(int segmentIndex, int intIndex)
				{
					// lazily compute int line array
					ComputeIntLineIndex();
					return gcnew Coordinate(_intPt[_intLineIndex[segmentIndex, intIndex]]);
				}

				int LineIntersector::GetIndexAlongSegment(int segmentIndex, int intIndex)
				{
					ComputeIntLineIndex();
					return _intLineIndex[segmentIndex, intIndex];
				}

				void LineIntersector::ComputeIntLineIndex(int segmentIndex)
				{
					double dist0 = GetEdgeDistance(segmentIndex, 0);
					double dist1 = GetEdgeDistance(segmentIndex, 1);
					if (dist0 > dist1)
					{
						_intLineIndex[segmentIndex, 0] = 0;
						_intLineIndex[segmentIndex, 1] = 1;
					}
					else
					{
						_intLineIndex[segmentIndex, 0] = 1;
						_intLineIndex[segmentIndex, 1] = 0;
					}
				}

				double LineIntersector::GetEdgeDistance(int segmentIndex, int intIndex)
				{
					double dist = ComputeEdgeDistance(_intPt[intIndex], _inputLines[segmentIndex, 0], _inputLines[segmentIndex, 1]);
					return dist;
				}

				bool LineIntersector::HasIntersection::get()
				{
					return _result != IntersectionTypes::NoIntersection;
				}

				int LineIntersector::IntersectionNum::get()
				{
					return safe_cast<int>(_result);
				}

				array<Coordinate^> ^LineIntersector::IntersectionPoints::get()
				{
					return _intPt;
				}

				void LineIntersector::IntersectionPoints::set(array<Coordinate^> ^value)
				{
					_intPt = value;
				}

				array<Coordinate^, 2> ^LineIntersector::InputLines::get()
				{
					return _inputLines;
				}

				void LineIntersector::InputLines::set(array<Coordinate^, 2> ^value)
				{
					_inputLines = value;
				}

				bool LineIntersector::IsCollinear::get()
				{
					return _result == IntersectionTypes::Collinear;
				}

				bool LineIntersector::IsEndPoint::get()
				{
					return HasIntersection && !_isProper;
				}

				bool LineIntersector::IsProper::get()
				{
					return HasIntersection && _isProper;
				}

				void LineIntersector::IsProper::set(bool value)
				{
					_isProper = value;
				}

				IntersectionTypes LineIntersector::Result::get()
				{
					return _result;
				}

				void LineIntersector::Result::set(IntersectionTypes value)
				{
					_result = value;
				}
			}
		}
	}
}
