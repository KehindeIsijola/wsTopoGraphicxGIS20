#pragma once

#include "IPointInRing.h"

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
using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Index::Bintree;
using namespace MapWindow::Analysis::Topology::Index::Chain;


namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{
				/// <summary>
				/// Implements <c>IPointInRing</c>
				/// using a <c>MonotoneChain</c>s and a <c>BinTree</c> index to increase performance.
				/// </summary>
				public ref class McPointInRing sealed : IPointInRing
				{
					/// <summary>
					/// 
					/// </summary>
				private:
					ref class McSelecter : MonotoneChainSelectAction
					{
					private:
						initonly McPointInRing ^_container;
						initonly Coordinate ^_p = Coordinate::Empty;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="container"></param>
						/// <param name="p"></param>
					public:
						McSelecter(McPointInRing ^container, Coordinate ^p);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="ls"></param>
						virtual void Select(LineSegment ^ls) override;
					};

				private:
					initonly ILinearRing ^_ring;
					Bintree ^_tree;
					int _crossings = 0; // number of segment/ray crossings

					initonly Interval ^_interval = gcnew Interval();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="ring"></param>
				public:
					McPointInRing(ILinearRing ^ring);

					/// <summary>
					/// 
					/// </summary>
				private:
					void BuildIndex();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pt"></param>
					/// <returns></returns>
				public:
					virtual bool IsInside(Coordinate ^pt) sealed;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="rayEnv"></param>
					/// <param name="mcSelecter"></param>
					/// <param name="mc"></param>
				private:
					static void TestMonotoneChain(IEnvelope ^rayEnv, MonotoneChainSelectAction ^mcSelecter, MonotoneChain ^mc);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p"></param>
					/// <param name="seg"></param>
					void TestLineSegment(Coordinate ^p, ILineSegmentBase ^seg);
				};
			}
		}
	}
}
