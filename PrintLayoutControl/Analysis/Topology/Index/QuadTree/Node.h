#pragma once

#include "NodeBase.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Analysis { namespace Topology { namespace Index { namespace Quadtree { ref class NodeBase; } } } } }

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

using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Quadtree
				{
					/// <summary>
					/// Represents a node of a <c>Quadtree</c>.  Nodes contain
					/// items which have a spatial extent corresponding to the node's position
					/// in the quadtree.
					/// </summary>
					public ref class Node : NodeBase
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="env"></param>
						/// <returns></returns>
					public:
						static Node ^CreateNode(IEnvelope ^env);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						/// <param name="addEnv"></param>
						/// <returns></returns>
						static Node ^CreateExpanded(Node ^node, IEnvelope ^addEnv);

					private:
						IEnvelope ^env;
						Coordinate ^centre;
						int level = 0;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="env"></param>
						/// <param name="level"></param>
					public:
						Node(IEnvelope ^env, int level);

						/// <summary>
						/// 
						/// </summary>
						property Envelope ^Envelope
						{
							virtual Geometries::Envelope ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <returns></returns>
					protected:
						virtual bool IsSearchMatch(IEnvelope ^searchEnv) override;

						/// <summary> 
						/// Returns the subquad containing the envelope.
						/// Creates the subquad if
						/// it does not already exist.
						/// </summary>
						/// <param name="searchEnv"></param>
					public:
						virtual Node ^GetNode(IEnvelope ^searchEnv);

						/// <summary>
						/// Returns the smallest <i>existing</i>
						/// node containing the envelope.
						/// </summary>
						/// <param name="searchEnv"></param>
						virtual NodeBase ^Find(IEnvelope ^searchEnv);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						virtual void InsertNode(Node ^node);

						/// <summary>
						/// Get the subquad for the index.
						/// If it doesn't exist, create it.
						/// </summary>
						/// <param name="index"></param>
					private:
						Node ^GetSubnode(int index);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="index"></param>
						/// <returns></returns>
						Node ^CreateSubnode(int index);
					};
				}
			}
		}
	}
}
