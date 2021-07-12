#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace KDTree { ref class HPoint; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace KDTree { ref class HRect; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace KDTree { ref class NearestNeighborList; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace KDTree { ref class FarthestNeighborList; } } } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the the original author of the file, which is an adaptation of the Java KDTree library implemented by Levy 
// and Heckel. This simplified version is written by Marco A. Alvarez
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the KDTreeDll
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford, shortly after 
// Allen Anselmo first added it to MapWinGeoProc in August 2008.  
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace KDTree
			{
				/// <summary>
				/// K-D Tree node class
				/// </summary>
				public ref class KdNode
				{

					#pragma region Class variables


					// these are seen by KDTree
				internal:
					initonly HPoint ^_k;
					Object ^_v;
					KdNode ^_left, ^_right;

				private:
					bool _isDeleted = false;

					#pragma endregion

					#pragma region Constructors

					/// <summary>
					/// Constructs a new instance of the KDNode.
					/// </summary>
					/// <param name="key">A Hyper Point representing the key to use for storing this value</param>
					/// <param name="value">A valid object value to use for copying this.</param>
					/// <remarks>The constructor is used only by class; other methods are static</remarks>
					KdNode(HPoint ^key, Object ^value);

					#pragma endregion

					#pragma region Methods

					/// <summary>
					/// Creates a string representation of this node
					/// </summary>
					/// <param name="depth">The depth of child nodes to search when creating the string.</param>
					/// <returns>A string representation of this node.</returns>
				public:
					String ^ToString(int depth);

					#pragma endregion

					#pragma region Properties

					/// <summary>
					/// Gets or sets whether this node has been _isDeleted
					/// </summary>
					property bool IsDeleted
					{
						bool get();
						void set(bool value);
					}

					#pragma endregion

					#pragma region Static Methods

					/// <summary>
					/// Inserts a
					/// </summary>
					/// <param name="key"></param>
					/// <param name="value"></param>
					/// <param name="t"></param>
					/// <param name="lev"></param>
					/// <param name="k"></param>
					/// <returns></returns>
					/// <remarks> Method ins translated from 352.ins.c of Gonnet and Baeza-Yates</remarks>
					static KdNode ^Insert(HPoint ^key, Object ^value, KdNode ^t, int lev, int k);



					/// <summary>
					/// Searches for a specific value
					/// </summary>
					/// <param name="key"></param>
					/// <param name="t"></param>
					/// <param name="k"></param>
					/// <returns></returns>
					/// <remarks>Method srch translated from 352.srch.c of Gonnet and Baeza-Yates</remarks>
					static KdNode ^Search(HPoint ^key, KdNode ^t, int k);

					/// <summary>
					/// Searches for values in a range
					/// </summary>
					/// <param name="lowk"></param>
					/// <param name="uppk"></param>
					/// <param name="t"></param>
					/// <param name="lev"></param>
					/// <param name="k"></param>
					/// <param name="v"></param>
					/// <remarks>Method rsearch translated from 352.range.c of Gonnet and Baeza-Yates</remarks>
					static void SearchRange(HPoint ^lowk, HPoint ^uppk, KdNode ^t, int lev, int k, List<KdNode^> ^v);


					/// <summary>
					/// Method Nearest Neighbor from Andrew Moore's thesis. Numbered
					/// comments are direct quotes from there. Step "SDL" is added to
					/// make the algorithm work correctly.  NearestNeighborList solution
					/// courtesy of Bjoern Heckel.
					/// </summary>
					/// <param name="kd"></param>
					/// <param name="target"></param>
					/// <param name="hr"></param>
					/// <param name="maxDistSqd"></param>
					/// <param name="lev"></param>
					/// <param name="k"></param>
					/// <param name="nnl"></param>
					static void Nnbr(KdNode ^kd, HPoint ^target, HRect ^hr, double maxDistSqd, int lev, int k, NearestNeighborList ^nnl);

					/// <summary>
					/// This method was written by Ted Dunsford by restructuring the nearest neighbor
					/// algorithm presented by Andrew and Bjoern
					/// </summary>
					/// <param name="kd">Since this is recursive, this represents the current node</param>
					/// <param name="target">The target is the HPoint that we are trying to calculate the farthest distance from</param>
					/// <param name="hr">In this case, the hr is the hyper rectangle bounding the region that must contain the furthest point.</param>
					/// <param name="maxDistSqd">The maximum distance that we have calculated thus far, and will therefore be testing against.</param>
					/// <param name="lev">The integer based level of that we have recursed to in the tree</param>
					/// <param name="k">The dimensionality of the kd tree</param>
					/// <param name="fnl">A list to contain the output, prioritized by distance</param>
					static void FarthestNeighbor(KdNode ^kd, HPoint ^target, HRect ^hr, double maxDistSqd, int lev, int k, FarthestNeighborList ^fnl);



					#pragma endregion

					#pragma region Private Functions

				private:
					static String ^Pad(int n);

					#pragma endregion
				};
			}
		}
	}
}
