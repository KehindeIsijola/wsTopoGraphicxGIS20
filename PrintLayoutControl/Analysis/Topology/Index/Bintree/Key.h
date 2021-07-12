#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Bintree { ref class Interval; } } } } }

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
using namespace System::Text;
using namespace MapWindow::Analysis::Topology::Index::Quadtree;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Bintree
				{
					/// <summary>
					/// A Key is a unique identifier for a node in a tree.
					/// It contains a lower-left point and a level number. The level number
					/// is the power of two for the size of the node envelope.
					/// </summary>
					public ref class Key
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
						/// <returns></returns>
					public:
						static int ComputeLevel(MapWindow::Analysis::Topology::Index::Bintree::Interval ^interval);

						// the fields which make up the key
					private:
						double pt = 0.0;
						int level = 0;

						// auxiliary data which is derived from the key for use in computation
						MapWindow::Analysis::Topology::Index::Bintree::Interval ^interval;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
					public:
						Key(MapWindow::Analysis::Topology::Index::Bintree::Interval ^interval);

						/// <summary>
						/// 
						/// </summary>
						property double Point
						{
							virtual double get();
						}

						/// <summary>
						/// 
						/// </summary>
						property int Level
						{
							virtual int get();
						}

						/// <summary>
						/// 
						/// </summary>
						property MapWindow::Analysis::Topology::Index::Bintree::Interval ^Interval
						{
							virtual MapWindow::Analysis::Topology::Index::Bintree::Interval ^get();
						}

						/// <summary>
						/// Return a square envelope containing the argument envelope,
						/// whose extent is a power of two and which is based at a power of 2.
						/// </summary>
						/// <param name="itemInterval"></param>
						virtual void ComputeKey(MapWindow::Analysis::Topology::Index::Bintree::Interval ^itemInterval);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="level"></param>
						/// <param name="itemInterval"></param>
					private:
						void ComputeInterval(int level, MapWindow::Analysis::Topology::Index::Bintree::Interval ^itemInterval);
					};
				}
			}
		}
	}
}
