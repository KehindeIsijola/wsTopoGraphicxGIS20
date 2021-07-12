#pragma once

using namespace System;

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

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Index::Sweepline;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Valid
				{
					/// <summary>
					/// Tests whether any of a set of <c>LinearRing</c>s are
					/// nested inside another ring in the set, using a <c>SweepLineIndex</c>
					/// index to speed up the comparisons.
					/// </summary>
					public ref class SweeplineNestedRingTester
					{
					private:
						initonly GeometryGraph ^_graph; // used to find non-node vertices
						initonly IList ^_rings = gcnew ArrayList();
						SweepLineIndex ^_sweepLine;
						Coordinate ^_nestedPt;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="graph"></param>
					public:
						SweeplineNestedRingTester(GeometryGraph ^graph);

						/// <summary>
						/// 
						/// </summary>
						property Coordinate ^NestedPoint
						{
							virtual Coordinate ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="ring"></param>
						virtual void Add(LinearRing ^ring);

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual bool IsNonNested();

						/// <summary>
						/// 
						/// </summary>
					private:
						void BuildIndex();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="innerRing"></param>
						/// <param name="searchRing"></param>
						/// <returns></returns>
						bool IsInside(ILinearRing ^innerRing, ILinearRing ^searchRing);

						/// <summary>
						/// 
						/// </summary>
					public:
						ref class OverlapAction : ISweepLineOverlapAction
						{
						private:
							initonly SweeplineNestedRingTester ^_container;
							bool _isNonNested = true;

							/// <summary>
							/// 
							/// </summary>
						public:
							property bool IsNonNested
							{
								virtual bool get();
							}

							/// <summary>
							/// 
							/// </summary>
							/// <param name="container"></param>
							OverlapAction(SweeplineNestedRingTester ^container);

							/// <summary>
							/// 
							/// </summary>
							/// <param name="s0"></param>
							/// <param name="s1"></param>
							virtual void Overlap(SweepLineInterval ^s0, SweepLineInterval ^s1);

						};
					};
				}
			}
		}
	}
}
