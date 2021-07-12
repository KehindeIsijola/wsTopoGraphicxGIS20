#include "SIRtree.h"
#include "IBoundable.h"
#include "Interval.h"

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

					int SIRtree::AnnonymousComparerImpl::Compare(Object ^o1, Object ^o2)
					{
						return (gcnew SIRtree())->CompareDoubles((safe_cast<Interval^>((safe_cast<IBoundable^>(o1))->Bounds))->Centre, (safe_cast<Interval^>((safe_cast<IBoundable^>(o2))->Bounds))->Centre);
					}

					bool SIRtree::AnonymousIntersectsOpImpl::Intersects(Object ^aBounds, Object ^bBounds)
					{
						return (safe_cast<Interval^>(aBounds))->Intersects(safe_cast<Interval^>(bBounds));
					}

					SIRtree::AnonymousAbstractNodeImpl::AnonymousAbstractNodeImpl(int nodeCapacity) : AbstractNode(nodeCapacity)
					{
					}

					Object ^SIRtree::AnonymousAbstractNodeImpl::ComputeBounds()
					{
						Interval ^bounds = nullptr;
						for (IEnumerator ^i = ChildBoundables->GetEnumerator(); i->MoveNext();)
						{
							IBoundable ^childBoundable = safe_cast<IBoundable^>(i->Current);
							if (bounds == nullptr)
							{
								 bounds = gcnew Interval(safe_cast<Interval^>(childBoundable->Bounds));
							}
							else
							{
								bounds->ExpandToInclude(safe_cast<Interval^>(childBoundable->Bounds));
							}
						}
						return bounds;
					}

					SIRtree::SIRtree() : SIRtree(10)
					{
					}

					SIRtree::SIRtree(int nodeCapacity) : AbstractSTRtree(nodeCapacity)
					{
					}

					AbstractNode ^SIRtree::CreateNode(int level)
					{
						return gcnew AnonymousAbstractNodeImpl(level);
					}

					void SIRtree::Insert(double x1, double x2, Object ^item)
					{
						AbstractSTRtree::Insert(gcnew Interval(Math::Min(x1, x2), Math::Max(x1, x2)), item);
					}

					IList ^SIRtree::Query(double x)
					{
						return Query(x, x);
					}

					IList ^SIRtree::Query(double x1, double x2)
					{
						return AbstractSTRtree::Query(gcnew Interval(Math::Min(x1, x2), Math::Max(x1, x2)));
					}

					IIntersectsOp ^SIRtree::IntersectsOp::get()
					{
						return intersectsOp;
					}

					IComparer ^SIRtree::GetComparer()
					{
						return comparator;
					}
				}
			}
		}
	}
}
