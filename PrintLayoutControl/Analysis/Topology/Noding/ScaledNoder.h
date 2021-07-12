#pragma once

#include "INoder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class INoder; } } } }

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
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				/// <summary>
				/// Wraps a <see cref="INoder" /> and transforms its input into the integer domain.
				/// This is intended for use with Snap-Rounding noders,
				/// which typically are only intended to work in the integer domain.
				/// Offsets can be provided to increase the number of digits of available precision.
				/// </summary>
				public ref class ScaledNoder : INoder
				{
				private:
					initonly INoder ^_noder;
					initonly double _scaleFactor;
					initonly double _offsetX;
					initonly double _offsetY;
					initonly bool _isScaled;

					/// <summary>
					/// Initializes a new instance of the <see cref="ScaledNoder"/> class.
					/// </summary>
					/// <param name="noder"></param>
					/// <param name="scaleFactor"></param>
				public:
					ScaledNoder(INoder ^noder, double scaleFactor);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="noder"></param>
					/// <param name="scaleFactor"></param>
					/// <param name="offsetX"></param>
					/// <param name="offsetY"></param>
					ScaledNoder(INoder ^noder, double scaleFactor, double offsetX, double offsetY);

					/// <summary>
					/// 
					/// </summary>
				private:
					property bool IsIntegerPrecision
					{
						bool get();
					}

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
				public:
					virtual IList ^GetNodedSubstrings() sealed;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="inputSegStrings"></param>
					virtual void ComputeNodes(IList ^inputSegStrings) sealed;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="segStrings"></param>
					/// <returns></returns>
				private:
					IList ^Scale(ICollection ^segStrings);
                            
							//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
							Object ^AnonymousMethod1(Object ^obj);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					/// <returns></returns>
					array<Coordinate^> ^Scale(IList<Coordinate^> ^pts);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="segStrings"></param>
					void Rescale(ICollection ^segStrings);
                            
							//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
							Object ^AnonymousMethod2(Object ^obj);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					void Rescale(IList<Coordinate^> ^pts);

				};
			}
		}
	}
}
