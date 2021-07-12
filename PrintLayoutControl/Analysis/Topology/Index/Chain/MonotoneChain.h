#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Chain { ref class MonotoneChainSelectAction; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Chain { ref class MonotoneChainOverlapAction; } } } } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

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
					/// <summary> 
					/// MonotoneChains are a way of partitioning the segments of a linestring to
					/// allow for fast searching of intersections.
					/// They have the following properties:
					/// the segments within a monotone chain will never intersect each other
					/// the envelope of any contiguous subset of the segments in a monotone chain
					/// is equal to the envelope of the endpoints of the subset.
					/// Property 1 means that there is no need to test pairs of segments from within
					/// the same monotone chain for intersection.
					/// Property 2 allows
					/// binary search to be used to find the intersection points of two monotone chains.
					/// For many types of real-world data, these properties eliminate a large number of
					/// segment comparisons, producing substantial speed gains.
					/// One of the goals of this implementation of MonotoneChains is to be
					/// as space and time efficient as possible. One design choice that aids this
					/// is that a MonotoneChain is based on a subarray of a list of points.
					/// This means that new arrays of points (potentially very large) do not
					/// have to be allocated.
					/// MonotoneChains support the following kinds of queries:
					/// Envelope select: determine all the segments in the chain which
					/// intersect a given envelope.
					/// Overlap: determine all the pairs of segments in two chains whose
					/// envelopes overlap.
					/// This implementation of MonotoneChains uses the concept of internal iterators
					/// to return the resultsets for the above queries.
					/// This has time and space advantages, since it
					/// is not necessary to build lists of instantiated objects to represent the segments
					/// returned by the query.
					/// However, it does mean that the queries are not thread-safe.
					/// </summary>
					public ref class MonotoneChain
					{
					private:
						initonly IList<Coordinate^> ^_pts;
						initonly int _start;
						initonly int _end;
						Envelope ^_env;
						initonly Object ^_context; // user-defined information
						int _id = 0; // useful for optimizing chain comparisons

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pts"></param>
						/// <param name="start"></param>
						/// <param name="end"></param>
						/// <param name="context"></param>
					public:
						MonotoneChain(IList<Coordinate^> ^pts, int start, int end, Object ^context);

						/// <summary>
						/// 
						/// </summary>
						property int Id
						{
							virtual int get();
							virtual void set(int value);
						}

						/// <summary>
						/// 
						/// </summary>
						property Object ^Context
						{
							virtual Object ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						property Envelope ^Envelope
						{
							virtual Envelope ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						property int StartIndex
						{
							virtual int get();
						}

						/// <summary>
						/// 
						/// </summary>
						property int EndIndex
						{
							virtual int get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="index"></param>
						/// <param name="ls"></param>
						virtual void GetLineSegment(int index, LineSegment ^%ls);

						/// <summary>
						/// Return the subsequence of coordinates forming this chain.
						/// Allocates a new array to hold the Coordinates.
						/// </summary>
						property array<Coordinate^> ^Coordinates
						{
							virtual array<Coordinate^> ^get();
						}

						/// <summary> 
						/// Determine all the line segments in the chain whose envelopes overlap
						/// the searchEnvelope, and process them.
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <param name="mcs"></param>
						virtual void Select(IEnvelope ^searchEnv, MonotoneChainSelectAction ^mcs);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <param name="start0"></param>
						/// <param name="end0"></param>
						/// <param name="mcs"></param>
					private:
						void ComputeSelect(IEnvelope ^searchEnv, int start0, int end0, MonotoneChainSelectAction ^mcs);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="mc"></param>
						/// <param name="mco"></param>
					public:
						virtual void ComputeOverlaps(MonotoneChain ^mc, MonotoneChainOverlapAction ^mco);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="start0"></param>
						/// <param name="end0"></param>
						/// <param name="mc"></param>
						/// <param name="start1"></param>
						/// <param name="end1"></param>
						/// <param name="mco"></param>
					private:
						void ComputeOverlaps(int start0, int end0, MonotoneChain ^mc, int start1, int end1, MonotoneChainOverlapAction ^mco);
					};
				}
			}
		}
	}
}
