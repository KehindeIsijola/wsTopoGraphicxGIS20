#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Precision { ref class CommonCoordinateFilter; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Precision { ref class CommonBits; } } } }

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

using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Precision
			{
				/// <summary>
				/// Allow computing and removing common mantissa bits from one or more Geometries.
				/// </summary>
				public ref class CommonBitsRemover
				{
				private:
					Coordinate ^commonCoord = nullptr;
					CommonCoordinateFilter ^ccFilter = gcnew CommonCoordinateFilter();

					/// <summary>
					/// 
					/// </summary>
				public:
					CommonBitsRemover();

					/// <summary>
					/// Add a point to the set of geometries whose common bits are
					/// being computed.  After this method has executed the
					/// common coordinate reflects the common bits of all added
					/// geometries.
					/// </summary>
					/// <param name="geom">A Geometry to test for common bits.</param>
					virtual void Add(IGeometry ^geom);

					/// <summary>
					/// The common bits of the Coordinates in the supplied Geometries.
					/// </summary>
					property Coordinate ^CommonCoordinate
					{
						virtual Coordinate ^get();
					}

					/// <summary>
					/// Removes the common coordinate bits from a Geometry.
					/// The coordinates of the Geometry are changed.
					/// </summary>
					/// <param name="geom">The Geometry from which to remove the common coordinate bits.</param>
					/// <returns>The shifted Geometry.</returns>
					virtual Geometry ^RemoveCommonBits(Geometry ^geom);

					/// <summary>
					/// Adds the common coordinate bits back into a Geometry.
					/// The coordinates of the Geometry are changed.
					/// </summary>
					/// <param name="geom">The Geometry to which to add the common coordinate bits.</param>
					/// <returns>The shifted Geometry.</returns>
					virtual void AddCommonBits(IGeometry ^geom);

					/// <summary>
					/// 
					/// </summary>
				public:
					ref class CommonCoordinateFilter : ICoordinateFilter
					{
					private:
						CommonBits ^commonBitsX = gcnew CommonBits();
						CommonBits ^commonBitsY = gcnew CommonBits();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="coord"></param>
					public:
						virtual void Filter(Coordinate ^coord);

						/// <summary>
						/// 
						/// </summary>
						property Coordinate ^CommonCoordinate
						{
							virtual Coordinate ^get();
						}
					};

					/// <summary>
					/// 
					/// </summary>
				private:
					ref class Translater : ICoordinateFilter
					{
					private:
						Coordinate ^trans = nullptr;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="trans"></param>
					public:
						Translater(Coordinate ^trans);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="coord"></param>
						virtual void Filter(Coordinate ^coord);
					};
				};
			}
		}
	}
}
