#pragma once
//#include "IGeometryCollection.h"
#include "Geometry.h"
#include "GeometryCollection.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryCollection; } }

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

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Iterates over all <c>Geometry</c>'s in a <c>GeometryCollection</c>. 
		/// Implements a pre-order depth-first traversal of the <c>GeometryCollection</c>
		/// (which may be nested). The original <c>GeometryCollection</c> is
		/// returned as well (as the first object), as are all sub-collections. It is
		/// simple to ignore the <c>GeometryCollection</c> objects if they are not
		/// needed.
		/// </summary>    
		public ref class GeometryCollectionEnumerator : Collections::IEnumerator
		{

			/// <summary>
			/// The <c>GeometryCollection</c> being iterated over.
			/// </summary>
		private:
			initonly GeometryCollection ^_parent;

			/// <summary>
			/// Indicates whether or not the first element (the <c>GeometryCollection</c>
			/// ) has been returned.
			/// </summary>
			bool _atStart = false;

			/// <summary>
			/// The number of <c>Geometry</c>s in the the <c>GeometryCollection</c>.
			/// </summary>
			initonly int _max;

			/// <summary>
			/// The index of the <c>Geometry</c> that will be returned when <c>next</c>
			/// is called.
			/// </summary>
			int _index = 0;

			/// <summary>
			/// The iterator over a nested <c>GeometryCollection</c>, or <c>null</c>
			/// if this <c>GeometryCollectionIterator</c> is not currently iterating
			/// over a nested <c>GeometryCollection</c>.
			/// </summary>
			GeometryCollectionEnumerator ^_subcollectionEnumerator;

			/// <summary>
			/// Constructs an iterator over the given <c>GeometryCollection</c>.
			/// </summary>
			/// <param name="parent">
			/// The collection over which to iterate; also, the first
			/// element returned by the iterator.
			/// </param>
		public:
			GeometryCollectionEnumerator(GeometryCollection ^parent);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual bool MoveNext();

			/// <summary>
			/// 
			/// </summary>
			property Object ^Current
			{
				virtual Object ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			virtual void Reset();
		};
	}
}
