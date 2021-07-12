#pragma once
#include "Label.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Geometry.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/IntersectionMatrix.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Analysis/Topology/Utilities/Assert.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Label; } }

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

using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary>
		/// A GraphComponent is the parent class for the objects'
		/// that form a graph.  Each GraphComponent can carry a
		/// Label.
		/// </summary>
		public ref class GraphComponent abstract
		{

			#pragma region Private Variables

		private:
			TopoGraphicxGIS::GeometriesGraph::Label ^_label;
			bool _isInResult = false;
			bool _isCovered = false;
			bool _isCoveredSet = false;
			bool _isVisited = false;

			#pragma endregion

			/// <summary>
			/// 
			/// </summary>
		public:
			GraphComponent();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="inLabel"></param>
			GraphComponent(TopoGraphicxGIS::GeometriesGraph::Label ^inLabel);

			/// <summary>
			/// 
			/// </summary>
			property TopoGraphicxGIS::GeometriesGraph::Label ^Label
			{
				virtual TopoGraphicxGIS::GeometriesGraph::Label ^get();
				virtual void set(TopoGraphicxGIS::GeometriesGraph::Label ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsInResult
			{
				virtual bool get();
				virtual void set(bool value);
			}



			/// <summary>
			/// 
			/// </summary>
			property bool IsCovered
			{
				virtual bool get();
				virtual void set(bool value);
			}


			/// <summary>
			/// 
			/// </summary>
			property bool IsCoveredSet
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsVisited
			{
				virtual bool get();
				virtual void set(bool value);
			}


			/// <summary>
			/// 
			/// </summary>
			/// <returns>
			/// A coordinate in this component (or null, if there are none).
			/// </returns>
			virtual property Coordinate ^Coordinate{Geometries::Coordinate ^get() abstract; void set(Coordinate ^value) abstract;}

			/// <summary>
			/// Compute the contribution to an IM for this component.
			/// </summary>
			virtual void ComputeIM(IntersectionMatrix ^im) abstract;

			/// <summary>
			/// An isolated component is one that does not intersect or touch any other
			/// component.  This is the case if the label has valid locations for
			/// only a single Geometry.
			/// </summary>
			/// <returns><c>true</c> if this component is isolated.</returns>
			virtual property bool IsIsolated{bool get() abstract;}

			/// <summary>
			/// Update the IM with the contribution for this component.
			/// A component only contributes if it has a labelling for both parent geometries.
			/// </summary>
			/// <param name="im"></param>
			virtual void UpdateIM(IntersectionMatrix ^im);
		};
	}
}
