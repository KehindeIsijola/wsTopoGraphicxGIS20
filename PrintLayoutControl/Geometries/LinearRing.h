#pragma once

#include "ILinearRing.h"
#include "LineString.h"
#include "Enums.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinate; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicLineString; } }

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
using namespace System::Collections::Generic;
using namespace System::Linq;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>  
		/// Basic implementation of <c>LinearRing</c>.
		/// The first and last point in the coordinate sequence must be equal.
		/// Either orientation of the ring is allowed.
		/// A valid ring must not self-intersect.
		/// </summary>
		[Serializable]
		public ref class LinearRing : LineString, ILinearRing
		{



			/// <summary>
			/// Creates a new instance of a linear ring where the enumerable collection of
			/// coordinates represents the set of coordinates to add to the ring.
			/// </summary>
			/// <param name="coordinates"></param>
		public:
			LinearRing(IEnumerable<Coordinate^> ^coordinates);

			/// <summary>
			/// Creates a new instance of a linear ring where the enumerable collection of
			/// coordinates represents the set of coordinates to add to the ring.
			/// </summary>
			/// <param name="coordinates"></param>
			LinearRing(IEnumerable<ICoordinate^> ^coordinates);

			/// <summary>
			/// Constructor
			/// </summary>
			/// <param name="linestringbase"></param>
			LinearRing(IBasicLineString ^linestringbase);

		private:
			void ValidateConstruction();

			/// <summary>
			/// 
			/// </summary>
		public:
			property bool IsSimple
			{
				virtual bool get() override;
			}


			/// <summary>
			/// Geometry Type
			/// </summary>
			property String ^GeometryType
			{
				virtual String ^get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsClosed
			{
				virtual bool get() override;
			}



			/* END ADDED BY MPAUL42: monoGIS team */
			/// <summary>
			/// This will always contain Line, even if it is technically empty
			/// </summary>
			property FeatureTypes FeatureType
			{
				virtual FeatureTypes get() override;
			}

		};
	}
}
