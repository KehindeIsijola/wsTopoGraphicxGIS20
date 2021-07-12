#pragma once

using namespace System;

#include "IGeometryCollection.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// A type specific MultiGeometry that specifically uses points
		/// </summary>
		public interface class IMultiPoint : IGeometryCollection
		{
			/// <summary>
			/// Gets or sets the point that resides at the specified index
			/// </summary>
			/// <param name="index">A zero-based integer index specifying the point to get or set</param>
			/// <returns></returns>
			property IPoint ^default[int]{IPoint ^get(int index); void set(int index, IPoint ^value);}
		};
	}
}
