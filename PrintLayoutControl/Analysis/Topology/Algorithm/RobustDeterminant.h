#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Text;

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{
				/// <summary> 
				/// Implements an algorithm to compute the
				/// sign of a 2x2 determinant for double precision values robustly.
				/// It is a direct translation of code developed by Olivier Devillers.
				/// 
				/// The original code carries the following copyright notice:
				/// ************************************************************************
				/// Author : Olivier Devillers
				/// Olivier.Devillers@sophia.inria.fr
				/// http:/www.inria.fr:/prisme/personnel/devillers/anglais/determinant.html
				/// *************************************************************************
				/// *************************************************************************
				/// Copyright (c) 1995  by  INRIA Prisme Project
				/// BP 93 06902 Sophia Antipolis Cedex, France.
				/// All rights reserved
				/// *************************************************************************
				/// </summary>
				public ref class RobustDeterminant
				{
					/// <summary>
					/// 
					/// </summary>
					/// <param name="x1"></param>
					/// <param name="y1"></param>
					/// <param name="x2"></param>
					/// <param name="y2"></param>
					/// <returns>
					/// returns -1 if the determinant is negative,
					/// returns  1 if the determinant is positive,
					/// retunrs  0 if the determinant is null.
					/// </returns>
				public:
					static int SignOfDet2x2(double x1, double y1, double x2, double y2);
				};
			}
		}
	}
}
