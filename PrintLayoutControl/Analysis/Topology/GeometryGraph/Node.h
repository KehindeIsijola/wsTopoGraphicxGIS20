#pragma once
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/IntersectionMatrix.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Coordinate.h"

#include "GraphComponent.h"
#include "EdgeEndStar.h"
#include "Label.h"
#include "EdgeEnd.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class EdgeEndStar; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class EdgeEnd; } }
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
using namespace System::IO;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary>
		/// 
		/// </summary>
		public ref class Node : GraphComponent
		{

		private:
			Geometries::Coordinate ^_coord = nullptr; // Only non-null if this node is precise.
			EdgeEndStar ^_edges = nullptr;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="coord"></param>
			/// <param name="edges"></param>
		public:
			Node(Geometries::Coordinate ^coord, EdgeEndStar ^edges);

			/// <summary>
			/// A Coordinate for this node
			/// </summary>
			property Geometries::Coordinate ^Coordinate
			{
				virtual Geometries::Coordinate ^get() override;
				virtual void set(Geometries::Coordinate ^value) override;

			}

			/// <summary>
			/// Gets the edges for this node
			/// </summary>
			property EdgeEndStar ^Edges
			{
				virtual EdgeEndStar ^get();
			protected:
				virtual void set(EdgeEndStar ^value);
			}

			/// <summary>
			/// Gets a boolean that is true if this node is isolated
			/// </summary>
			property bool IsIsolated
			{
				virtual bool get() override;
			}

			/// <summary>
			/// Basic nodes do not compute IMs.
			/// </summary>
			/// <param name="im"></param>
			virtual void ComputeIM(IntersectionMatrix ^im) override;

			/// <summary> 
			/// Add the edge to the list of edges at this node.
			/// </summary>
			/// <param name="e"></param>
			virtual void Add(EdgeEnd ^e);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="n"></param>
			virtual void MergeLabel(Node ^n);

			/// <summary>
			/// To merge labels for two nodes,
			/// the merged location for each LabelElement is computed.
			/// The location for the corresponding node LabelElement is set to the result,
			/// as long as the location is non-null.
			/// </summary>
			/// <param name="label2"></param>
			virtual void MergeLabel(TopoGraphicxGIS::GeometriesGraph::Label ^label2);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="argIndex"></param>
			/// <param name="onLocation"></param>
			virtual void SetLabel(int argIndex, Locations ^onLocation);

			/// <summary> 
			/// Updates the label of a node to BOUNDARY,
			/// obeying the mod-2 boundaryDetermination rule.
			/// </summary>
			/// <param name="argIndex"></param>
			virtual void SetLabelBoundary(int argIndex);

			/// <summary> 
			/// The location for a given eltIndex for a node will be one
			/// of { Null, Interior, Boundary }.
			/// A node may be on both the boundary and the interior of a point;
			/// in this case, the rule is that the node is considered to be in the boundary.
			/// The merged location is the maximum of the two input values.
			/// </summary>
			/// <param name="label2"></param>
			/// <param name="eltIndex"></param>
			virtual Locations ^ComputeMergedLocation(TopoGraphicxGIS::GeometriesGraph::Label ^label2, int eltIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void Write(StreamWriter ^outstream);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;
		};
	}
}
