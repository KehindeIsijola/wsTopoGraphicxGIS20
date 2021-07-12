#pragma once

#include "../GeometryGraphOperation.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Relate { ref class RelateComputer; } } } } }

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


using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Operation;
using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Relate
				{
					/// <summary>
					/// Implements the <c>Relate()</c> operation on <c>Geometry</c>s.
					/// </summary>
					public ref class RelateOp : GeometryGraphOperation
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="a"></param>
						/// <param name="b"></param>
						/// <returns></returns>
					public:
						static IntersectionMatrix ^Relate(IGeometry ^a, IGeometry ^b);

					private:
						RelateComputer ^relate = nullptr;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="g0"></param>
						/// <param name="g1"></param>
					public:
						RelateOp(IGeometry ^g0, IGeometry ^g1);

						/// <summary>
						/// 
						/// </summary>
						property IntersectionMatrix ^IntersectionMatrix
						{
							virtual IntersectionMatrix ^get();
						}
					};
				}
			}
		}
	}
}
