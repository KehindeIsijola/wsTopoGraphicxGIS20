#pragma once

#include "AbstractSTRtree.h"
#include "AbstractNode.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Strtree { ref class AbstractNode; } } } } }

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

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Strtree
				{
					/// <summary>
					/// One-dimensional version of an STR-packed R-tree. SIR stands for
					/// "Sort-Interval-Recursive". STR-packed R-trees are described in:
					/// P. Rigaux, Michel Scholl and Agnes Voisard. Spatial Databases With
					/// Application To GIS. Morgan Kaufmann, San Francisco, 2002.
					/// </summary>
					public ref class SIRtree : AbstractSTRtree
					{
						/// <summary>
						/// 
						/// </summary>
					private:
						ref class AnnonymousComparerImpl : IComparer
						{
							/// <summary>
							/// 
							/// </summary>
							/// <param name="o1"></param>
							/// <param name="o2"></param>
							/// <returns></returns>

						public:
							virtual int Compare(Object ^o1, Object ^o2) sealed;
						};

						/// <summary>
						/// 
						/// </summary>
					private:
						ref class AnonymousIntersectsOpImpl : IIntersectsOp
						{
							/// <summary>
							/// 
							/// </summary>
							/// <param name="aBounds"></param>
							/// <param name="bBounds"></param>
							/// <returns></returns>
						public:
							virtual bool Intersects(Object ^aBounds, Object ^bBounds) sealed;
						};

						/// <summary>
						/// 
						/// </summary>
					private:
						ref class AnonymousAbstractNodeImpl : AbstractNode
						{
							/// <summary>
							/// 
							/// </summary>
							/// <param name="nodeCapacity"></param>
						public:
							AnonymousAbstractNodeImpl(int nodeCapacity);

							/// <summary>
							/// 
							/// </summary>
							/// <returns></returns>
						protected:
							virtual Object ^ComputeBounds() override;
						};

					private:
						IComparer ^comparator = gcnew AnnonymousComparerImpl();
						IIntersectsOp ^intersectsOp = gcnew AnonymousIntersectsOpImpl();

						/// <summary> 
						/// Constructs an SIRtree with the default (10) node capacity.
						/// </summary>
					public:
						SIRtree();

						/// <summary> 
						/// Constructs an SIRtree with the given maximum number of child nodes that
						/// a node may have.
						/// </summary>
						SIRtree(int nodeCapacity);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="level"></param>
						/// <returns></returns>
					protected:
						virtual AbstractNode ^CreateNode(int level) override;

						/// <summary> 
						/// Inserts an item having the given bounds into the tree.
						/// </summary>
						/// <param name="x1"></param>
						/// <param name="x2"></param>
						/// <param name="item"></param>
					public:
						virtual void Insert(double x1, double x2, Object ^item);

						/// <summary>
						/// Returns items whose bounds intersect the given value.
						/// </summary>
						/// <param name="x"></param>
						virtual IList ^Query(double x);

						/// <summary> 
						/// Returns items whose bounds intersect the given bounds.
						/// </summary>
						/// <param name="x1">Possibly equal to x2.</param>
						/// <param name="x2">Possibly equal to x1.</param>
						virtual IList ^Query(double x1, double x2);

						/// <summary>
						/// 
						/// </summary>
					protected:
						property IIntersectsOp ^IntersectsOp
						{
							virtual IIntersectsOp ^get() override;
						}

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual IComparer ^GetComparer() override;
					};
				}
			}
		}
	}
}
