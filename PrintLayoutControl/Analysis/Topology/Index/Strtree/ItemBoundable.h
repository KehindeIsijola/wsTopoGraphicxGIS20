#pragma once

#include "IBoundable.h"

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

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Strtree
				{
					/// <summary>
					/// Boundable wrapper for a non-Boundable spatial object. Used internally by
					/// AbstractSTRtree.
					/// </summary>
					public ref class ItemBoundable : IBoundable
					{
					private:
						Object ^bounds;
						Object ^item;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="bounds"></param>
						/// <param name="item"></param>
					public:
						ItemBoundable(Object ^bounds, Object ^item);

						/// <summary>
						/// 
						/// </summary>
						property Object ^Bounds
						{
							virtual Object ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						property Object ^Item
						{
							virtual Object ^get();
						}
					};
				}
			}
		}
	}
}
