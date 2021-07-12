#pragma once

#include "../ISpatialIndex.h"
#include "Root.h"
#include "../ArrayListVisitor.h"
#include "../IItemVisitor.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Envelope.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Analysis { namespace Topology { namespace Index { namespace Quadtree { ref class Root; } } } } }
namespace TopoGraphicxGIS { namespace Analysis { namespace Topology { namespace Index { ref class IItemVisitor; } } } }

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
					/// A Quadtree is a spatial index structure for efficient querying
					/// of 2D rectangles.  If other kinds of spatial objects
					/// need to be indexed they can be represented by their
					/// envelopes    
					/// The quadtree structure is used to provide a primary filter
					/// for range rectangle queries.  The Query() method returns a list of
					/// all objects which may intersect the query rectangle.  Note that
					/// it may return objects which do not in fact intersect.
					/// A secondary filter is required to test for exact intersection.
					/// Of course, this secondary filter may consist of other tests besides
					/// intersection, such as testing other kinds of spatial relationships.
					/// This implementation does not require specifying the extent of the inserted
					/// items beforehand.  It will automatically expand to accomodate any extent
					/// of dataset.
					/// This data structure is also known as an <c>MX-CIF quadtree</c>
					/// following the usage of Samet and others.
					/// </summary>
					public ref class Quadtree : ISpatialIndex
					{
						/// <summary>
						/// Ensure that the envelope for the inserted item has non-zero extents.
						/// Use the current minExtent to pad the envelope, if necessary.
						/// </summary>
						/// <param name="itemEnv"></param>
						/// <param name="minExtent"></param>
					public:
						static Envelope ^EnsureExtent(Envelope ^itemEnv, double minExtent);

					private:
						Root ^root;

						/// <summary>
						/// minExtent is the minimum envelope extent of all items
						/// inserted into the tree so far. It is used as a heuristic value
						/// to construct non-zero envelopes for features with zero X and/or Y extent.
						/// Start with a non-zero extent, in case the first feature inserted has
						/// a zero extent in both directions.  This value may be non-optimal, but
						/// only one feature will be inserted with this value.
						/// </summary>
						double minExtent = 1.0;

						/// <summary>
						/// Constructs a Quadtree with zero items.
						/// </summary>
					public:
						Quadtree();

						/// <summary> 
						/// Returns the number of levels in the tree.
						/// </summary>
						property int Depth
						{
							virtual int get();
						}

						/// <summary> 
						/// Returns the number of items in the tree.
						/// </summary>
						property int Count
						{
							virtual int get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="itemEnv"></param>
						/// <param name="item"></param>
						virtual void Insert(Envelope ^itemEnv, Object ^item);

						/// <summary> 
						/// Removes a single item from the tree.
						/// </summary>
						/// <param name="itemEnv">The Envelope of the item to remove.</param>
						/// <param name="item">The item to remove.</param>
						/// <returns><c>true</c> if the item was found.</returns>
						virtual bool Remove(Envelope ^itemEnv, Object ^item);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <returns></returns>
						virtual Collections::IList ^Query(Envelope ^searchEnv);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <param name="visitor"></param>
						virtual void Query(Envelope ^searchEnv, IItemVisitor ^visitor);

						/// <summary>
						/// Return a list of all items in the Quadtree.
						/// </summary>
						virtual Collections::IList ^QueryAll();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="itemEnv"></param>
					private:
						void CollectStats(Envelope ^itemEnv);
					};
				}
			}
		}
	}
}
