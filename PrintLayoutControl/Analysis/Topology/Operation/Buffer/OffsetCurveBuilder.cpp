#include "OffsetCurveBuilder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Buffer
				{

					OffsetCurveBuilder::OffsetCurveBuilder(PrecisionModel ^precisionModel) : OffsetCurveBuilder(precisionModel, DefaultQuadrantSegments)
					{
					}

					OffsetCurveBuilder::OffsetCurveBuilder(PrecisionModel ^precisionModel, int quadrantSegments)
					{
						_precisionModel = precisionModel;
						// compute intersections in full precision, to provide accuracy
						// the points are rounded as they are inserted into the curve line
						_li = gcnew RobustLineIntersector();
						int limitedQuadSegs = quadrantSegments < 1 ? 1 : quadrantSegments;
						_filletAngleQuantum = Math::PI / 2.0 / limitedQuadSegs;
					}

					BufferStyles ^OffsetCurveBuilder::EndCapStyle::get()
					{
						return _endCapStyle;
					}

					void OffsetCurveBuilder::EndCapStyle::set(BufferStyles ^value)
					{
						_endCapStyle = value;
					}

					IList ^OffsetCurveBuilder::GetLineCurve(IList<Coordinate^> ^inputPts, double distance)
					{
						IList ^lineList = gcnew ArrayList();
						// a zero or negative width buffer of a line/point is empty
						if (distance <= 0.0)
						{
							return lineList;
						}
						Init(distance);
						if (inputPts->Count <= 1)
						{
							switch (_endCapStyle)
							{
								case BufferStyles::CapRound:
									AddCircle(inputPts[0], distance);
									break;
								case BufferStyles::CapSquare:
									AddSquare(inputPts[0], distance);
									break;
								default:
									// default is for buffer to be empty (e.g. for a butt line cap);
									break;
							}
						}
						else
						{
							ComputeLineBufferCurve(inputPts);
						}
						IList<Coordinate^> ^lineCoord = Coordinates;
						lineList->Add(lineCoord);
						return lineList;
					}

					IList ^OffsetCurveBuilder::GetRingCurve(IList<Coordinate^> ^inputPts, Positions side, double distance)
					{
						IList ^lineList = gcnew ArrayList();
						Init(distance);
						if (inputPts->Count <= 2)
						{
							return GetLineCurve(inputPts, distance);
						}
						// optimize creating ring for for zero distance
						if (distance == 0.0)
						{
							lineList->Add(CopyCoordinates(inputPts));
							return lineList;
						}
						ComputeRingBufferCurve(inputPts, side);
						lineList->Add(Coordinates);
						return lineList;
					}

					IList<Coordinate^> ^OffsetCurveBuilder::CopyCoordinates(IEnumerable<Coordinate^> ^pts)
					{
						return pts->CloneList();
					}

					void OffsetCurveBuilder::Init(double distance)
					{
						_distance = distance;
						//maxCurveSegmentError = distance * (1 - Math.Cos(_filletAngleQuantum / 2.0));
						_ptList = gcnew List<Coordinate^>();
					}

					IList<Coordinate^> ^OffsetCurveBuilder::Coordinates::get()
					{
						// check that points are a ring - add the startpoint again if they are not
						if (_ptList->Count > 1)
						{
							Coordinate ^start = _ptList->First();
							Coordinate ^end = _ptList->Last();
							if (!start->Equals(end))
							{
								AddPt(start);
							}
						}
						return _ptList;
					}

					void OffsetCurveBuilder::ComputeLineBufferCurve(IList<Coordinate^> ^inputPts)
					{
						int n = inputPts->Count - 1;

						// compute points for left side of line
						InitSideSegments(inputPts[0], inputPts[1], Positions::Left);
						for (int i = 2; i <= n; i++)
						{
							AddNextSegment(inputPts[i], true);
						}
						AddLastSegment();
						// add line cap for end of line
						AddLineEndCap(inputPts[n - 1], inputPts[n]);

						// compute points for right side of line
						InitSideSegments(inputPts[n], inputPts[n - 1], Positions::Left);
						for (int i = n - 2; i >= 0; i--)
						{
							AddNextSegment(inputPts[i], true);
						}
						AddLastSegment();

						// add line cap for start of line
						AddLineEndCap(inputPts[1], inputPts[0]);
						ClosePts();
					}

					void OffsetCurveBuilder::ComputeRingBufferCurve(IList<Coordinate^> ^inputPts, Positions side)
					{
						int n = inputPts->Count - 1;
						InitSideSegments(inputPts[n - 1], inputPts[0], side);
						for (int i = 1; i <= n; i++)
						{
							bool addStartPoint = i != 1;
							AddNextSegment(inputPts[i], addStartPoint);
						}
						ClosePts();
					}

					void OffsetCurveBuilder::AddPt(Coordinate ^pt)
					{
						Coordinate ^bufPt = gcnew Coordinate(pt);
						_precisionModel->MakePrecise(bufPt);
						// don't add duplicate points
						Coordinate ^lastPt = nullptr;
						if (_ptList->Count >= 1)
						{
							lastPt = _ptList->Last();
						}
						if (lastPt != nullptr && bufPt->Equals(lastPt))
						{
							return;
						}
						_ptList->Add(bufPt);
					}

					void OffsetCurveBuilder::ClosePts()
					{
						if (_ptList->Count < 1)
						{
							return;
						}
						Coordinate ^startPt = gcnew Coordinate(_ptList[0]);
						Coordinate ^lastPt = safe_cast<Coordinate^>(_ptList[_ptList->Count - 1]);
						if (startPt->Equals(lastPt))
						{
							return;
						}
						_ptList->Add(startPt);
					}

					void OffsetCurveBuilder::InitSideSegments(Coordinate ^s1, Coordinate ^s2, Positions side)
					{
						_s1 = s1;
						_s2 = s2;
						_side = side;
						_seg1->SetCoordinates(s1, s2);
						ComputeOffsetSegment(_seg1, side, _distance, _offset1);
					}

					void OffsetCurveBuilder::AddNextSegment(Coordinate ^p, bool addStartPoint)
					{
						// s0-s1-s2 are the coordinates of the previous segment and the current one
						_s0 = _s1;
						_s1 = _s2;
						_s2 = p;
						_seg0->SetCoordinates(_s0, _s1);
						ComputeOffsetSegment(_seg0, _side, _distance, _offset0);
						_seg1->SetCoordinates(_s1, _s2);
						ComputeOffsetSegment(_seg1, _side, _distance, _offset1);

						// do nothing if points are equal
						if (_s1->Equals(_s2))
						{
							return;
						}

						int orientation = CGAlgorithms::ComputeOrientation(_s0, _s1, _s2);
						bool outsideTurn = (orientation == CGAlgorithms::Clockwise && _side == Positions::Left) || (orientation == CGAlgorithms::CounterClockwise && _side == Positions::Right);

						if (orientation == 0) // lines are collinear
						{
							_li->ComputeIntersection(_s0, _s1, _s1, _s2);
							int numInt = _li->IntersectionNum;
							/*
							* if numInt is < 2, the lines are parallel and in the same direction.
							* In this case the point can be ignored, since the offset lines will also be
							* parallel.
							*/
							if (numInt >= 2)
							{
								/*
								* segments are collinear but reversing.  Have to add an "end-cap" fillet
								* all the way around to other direction
								* This case should ONLY happen for LineStrings, so the orientation is always CW.
								* (Polygons can never have two consecutive segments which are parallel but reversed,
								* because that would be a self intersection.
								*/
								AddFillet(_s1, _offset0->P1, _offset1->P0, CGAlgorithms::Clockwise, _distance);
							}
						}
						else if (outsideTurn)
						{
							// add a fillet to connect the endpoints of the offset segments
							if (addStartPoint)
							{
								AddPt(_offset0->P1);
							}
							AddFillet(_s1, _offset0->P1, _offset1->P0, orientation, _distance);
							AddPt(_offset1->P0);
						}
						else // inside turn
						{
							/*
							 * add intersection point of offset segments (if any)
							 */
							_li->ComputeIntersection(_offset0->P0, _offset0->P1, _offset1->P0, _offset1->P1);
							if (_li->HasIntersection)
							{
								AddPt(_li->GetIntersection(0));
							}
							else
							{
								/*
								* If no intersection, it means the angle is so small and/or the offset so large
								* that the offsets segments don't intersect.
								* In this case we must add a offset joining curve to make sure the buffer line
								* is continuous and tracks the buffer correctly around the corner.
								* Notice that the joining curve won't appear in the final buffer.
								*
								* The intersection test above is vulnerable to robustness errors;
								* i.e. it may be that the offsets should intersect very close to their
								* endpoints, but don't due to rounding.  To handle this situation
								* appropriately, we use the following test:
								* If the offset points are very close, don't add a joining curve
								* but simply use one of the offset points
								*/
								if ((gcnew Coordinate(_offset0->P1))->Distance(_offset1->P0) < _distance / 1000.0)
								{
									AddPt(_offset0->P1);
								}
								else
								{
									// add endpoint of this segment offset
									AddPt(_offset0->P1);
									// <FIX> MD - add in centre point of corner, to make sure offset closer lines have correct topology
									AddPt(_s1);
									AddPt(_offset1->P0);
								}
							}
						}
					}

					void OffsetCurveBuilder::AddLastSegment()
					{
						AddPt(_offset1->P1);
					}

					void OffsetCurveBuilder::ComputeOffsetSegment(ILineSegmentBase ^seg, Positions side, double distance, ILineSegmentBase ^offset)
					{
						int sideSign = side == Positions::Left ? 1 : -1;
						double dx = seg->P1.X - seg->P0.X;
						double dy = seg->P1.Y - seg->P0.Y;
						double len = Math::Sqrt(dx * dx + dy * dy);
						// u is the vector that is the length of the offset, in the direction of the segment
						double ux = sideSign * distance * dx / len;
						double uy = sideSign * distance * dy / len;
						offset->P0->X = seg->P0.X - uy;
						offset->P0->Y = seg->P0.Y + ux;
						offset->P1->X = seg->P1.X - uy;
						offset->P1->Y = seg->P1.Y + ux;
					}

					void OffsetCurveBuilder::AddLineEndCap(Coordinate ^p0, Coordinate ^p1)
					{
						LineSegment ^seg = gcnew LineSegment(p0, p1);

						LineSegment ^offsetL = gcnew LineSegment();
						ComputeOffsetSegment(seg, Positions::Left, _distance, offsetL);
						LineSegment ^offsetR = gcnew LineSegment();
						ComputeOffsetSegment(seg, Positions::Right, _distance, offsetR);

						double dx = p1->X - p0->X;
						double dy = p1->Y - p0->Y;
						double angle = Math::Atan2(dy, dx);

						switch (_endCapStyle)
						{
							case BufferStyles::CapRound:
								// add offset seg points with a fillet between them
								AddPt(offsetL->P1);
								AddFillet(p1, angle + Math::PI / 2, angle - Math::PI / 2, CGAlgorithms::Clockwise, _distance);
								AddPt(offsetR->P1);
								break;
							case BufferStyles::CapButt:
								// only offset segment points are added
								AddPt(offsetL->P1);
								AddPt(offsetR->P1);
								break;
							case BufferStyles::CapSquare:
							{
								// add a square defined by extensions of the offset segment endpoints
								Coordinate ^squareCapSideOffset = gcnew Coordinate();
								squareCapSideOffset->X = Math::Abs(_distance) * Math::Cos(angle);
								squareCapSideOffset->Y = Math::Abs(_distance) * Math::Sin(angle);

								Coordinate ^squareCapLOffset = gcnew Coordinate(offsetL->P1.X + squareCapSideOffset->X, offsetL->P1.Y + squareCapSideOffset->Y);
								Coordinate ^squareCapROffset = gcnew Coordinate(offsetR->P1.X + squareCapSideOffset->X, offsetR->P1.Y + squareCapSideOffset->Y);
								AddPt(squareCapLOffset);
								AddPt(squareCapROffset);
								break;
							}
							default:
								break;
						}
					}

					void OffsetCurveBuilder::AddFillet(Coordinate ^p, Coordinate ^p0, Coordinate ^p1, int direction, double distance)
					{
						double dx0 = p0->X - p->X;
						double dy0 = p0->Y - p->Y;
						double startAngle = Math::Atan2(dy0, dx0);
						double dx1 = p1->X - p->X;
						double dy1 = p1->Y - p->Y;
						double endAngle = Math::Atan2(dy1, dx1);

						if (direction == CGAlgorithms::Clockwise)
						{
							if (startAngle <= endAngle)
							{
								startAngle += 2.0 * Math::PI;
							}
						}
						else // direction == CounterClockwise
						{
							if (startAngle >= endAngle)
							{
								startAngle -= 2.0 * Math::PI;
							}
						}

						AddPt(p0);
						AddFillet(p, startAngle, endAngle, direction, distance);
						AddPt(p1);
					}

					void OffsetCurveBuilder::AddFillet(Coordinate ^p, double startAngle, double endAngle, int direction, double distance)
					{
						int directionFactor = direction == CGAlgorithms::Clockwise ? -1 : 1;

						double totalAngle = Math::Abs(startAngle - endAngle);
						int nSegs = safe_cast<int>(totalAngle / _filletAngleQuantum + 0.5);

						if (nSegs < 1)
						{
							return; // no segments because angle is less than increment - nothing to do!
						}

						// choose angle increment so that each segment has equal length
						constexpr double initAngle = 0.0;
						double currAngleInc = totalAngle / nSegs;

						double currAngle = initAngle;
						Coordinate ^pt = gcnew Coordinate();
						while (currAngle < totalAngle)
						{
							double angle = startAngle + directionFactor * currAngle;
							pt->X = p->X + distance * Math::Cos(angle);
							pt->Y = p->Y + distance * Math::Sin(angle);
							AddPt(pt);
							currAngle += currAngleInc;
						}
					}

					void OffsetCurveBuilder::AddCircle(Coordinate ^p, double distance)
					{
						// add start point
						Coordinate ^pt = gcnew Coordinate(p->X + distance, p->Y);
						AddPt(pt);
						AddFillet(p, 0.0, 2.0 * Math::PI, -1, distance);
					}

					void OffsetCurveBuilder::AddSquare(Coordinate ^p, double distance)
					{
						// add start point
						AddPt(gcnew Coordinate(p->X + distance, p->Y + distance));
						AddPt(gcnew Coordinate(p->X + distance, p->Y - distance));
						AddPt(gcnew Coordinate(p->X - distance, p->Y - distance));
						AddPt(gcnew Coordinate(p->X - distance, p->Y + distance));
						AddPt(gcnew Coordinate(p->X + distance, p->Y + distance));
					}
				}
			}
		}
	}
}
