using namespace System;

#include "MonotoneChain.h"
#include "MonotoneChainSelectAction.h"
#include "MonotoneChainOverlapAction.h"

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Chain
				{

					MonotoneChain::MonotoneChain(IList<Coordinate^> ^pts, int start, int end, Object ^context)
					{
						_pts = pts;
						_start = start;
						_end = end;
						_context = context;
					}

					int MonotoneChain::Id::get()
					{
						return _id;
					}

					void MonotoneChain::Id::set(int value)
					{
						_id = value;
					}

					Object ^MonotoneChain::Context::get()
					{
						return _context;
					}

					Envelope ^MonotoneChain::Envelope::get()
					{
						if (_env == nullptr)
						{
							Coordinate ^p0 = _pts[_start];
							Coordinate ^p1 = _pts[_end];
							_env = gcnew Envelope(p0, p1);
						}
						return _env;
					}

					int MonotoneChain::StartIndex::get()
					{
						return _start;
					}

					int MonotoneChain::EndIndex::get()
					{
						return _end;
					}

					void MonotoneChain::GetLineSegment(int index, LineSegment ^%ls)
					{
						ls->P0 = _pts[index];
						ls->P1 = _pts[index + 1];
					}

					array<Coordinate^> ^MonotoneChain::Coordinates::get()
					{
						array<Coordinate^> ^coord = gcnew array<Coordinate^>(_end - _start + 1);
						int index = 0;
						for (int i = _start; i <= _end; i++)
						{
							coord[index++] = _pts[i];
						}
						return coord;
					}

					void MonotoneChain::Select(IEnvelope ^searchEnv, MonotoneChainSelectAction ^mcs)
					{
						ComputeSelect(searchEnv, _start, _end, mcs);
					}

					void MonotoneChain::ComputeSelect(IEnvelope ^searchEnv, int start0, int end0, MonotoneChainSelectAction ^mcs)
					{
						Coordinate ^p0 = _pts[start0];
						Coordinate ^p1 = _pts[end0];
						mcs->TempEnv1->Init(p0, p1);

						// terminating condition for the recursion
						if (end0 - start0 == 1)
						{
							mcs->Select(this, start0);
							return;
						}
						// nothing to do if the envelopes don't overlap
						if (!searchEnv->Intersects(mcs->TempEnv1))
						{
							return;
						}

						// the chains overlap, so split each in half and iterate  (binary search)
						int mid = (start0 + end0) / 2;

						// Assert: mid != start or end (since we checked above for end - start <= 1)
						// check terminating conditions before recursing
						if (start0 < mid)
						{
							ComputeSelect(searchEnv, start0, mid, mcs);
						}
						if (mid < end0)
						{
							ComputeSelect(searchEnv, mid, end0, mcs);
						}
					}

					void MonotoneChain::ComputeOverlaps(MonotoneChain ^mc, MonotoneChainOverlapAction ^mco)
					{
						ComputeOverlaps(_start, _end, mc, mc->_start, mc->_end, mco);
					}

					void MonotoneChain::ComputeOverlaps(int start0, int end0, MonotoneChain ^mc, int start1, int end1, MonotoneChainOverlapAction ^mco)
					{
						Coordinate ^p00 = _pts[start0];
						Coordinate ^p01 = _pts[end0];
						Coordinate ^p10 = mc->_pts[start1];
						Coordinate ^p11 = mc->_pts[end1];

						// terminating condition for the recursion
						if (end0 - start0 == 1 && end1 - start1 == 1)
						{
							mco->Overlap(this, start0, mc, start1);
							return;
						}
						// nothing to do if the envelopes of these chains don't overlap
						mco->TempEnv1->Init(p00, p01);
						mco->TempEnv2->Init(p10, p11);
						if (!mco->TempEnv1->Intersects(mco->TempEnv2))
						{
							return;
						}

						// the chains overlap, so split each in half and iterate  (binary search)
						int mid0 = (start0 + end0) / 2;
						int mid1 = (start1 + end1) / 2;

						// Assert: mid != start or end (since we checked above for end - start <= 1)
						// check terminating conditions before recursing
						if (start0 < mid0)
						{
							if (start1 < mid1)
							{
								ComputeOverlaps(start0, mid0, mc, start1, mid1, mco);
							}
							if (mid1 < end1)
							{
								ComputeOverlaps(start0, mid0, mc, mid1, end1, mco);
							}
						}
						if (mid0 < end0)
						{
							if (start1 < mid1)
							{
								ComputeOverlaps(mid0, end0, mc, start1, mid1, mco);
							}
							if (mid1 < end1)
							{
								ComputeOverlaps(mid0, end0, mc, mid1, end1, mco);
							}
						}
					}
				}
			}
		}
	}
}
