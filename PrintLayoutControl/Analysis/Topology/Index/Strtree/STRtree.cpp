#include "STRtree.h"
#include "IBoundable.h"
#include "../IItemVisitor.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Utilities;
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

					STRtree::AnonymousXComparerImpl::AnonymousXComparerImpl(STRtree ^container)
					{
						this->container = container;
					}

					int STRtree::AnonymousXComparerImpl::Compare(Object ^o1, Object ^o2)
					{
						return container->CompareDoubles(container->CentreX(safe_cast<Envelope^>((safe_cast<IBoundable^>(o1))->Bounds)), container->CentreX(safe_cast<Envelope^>((safe_cast<IBoundable^>(o2))->Bounds)));
					}

					STRtree::AnonymousYComparerImpl::AnonymousYComparerImpl(STRtree ^container)
					{
						this->container = container;
					}

					int STRtree::AnonymousYComparerImpl::Compare(Object ^o1, Object ^o2)
					{
						return container->CompareDoubles(container->CentreY(safe_cast<Envelope^>((safe_cast<IBoundable^>(o1))->Bounds)), container->CentreY(safe_cast<Envelope^>((safe_cast<IBoundable^>(o2))->Bounds)));
					}

					STRtree::AnonymousAbstractNodeImpl::AnonymousAbstractNodeImpl(int nodeCapacity) : AbstractNode(nodeCapacity)
					{
					}

					Object ^STRtree::AnonymousAbstractNodeImpl::ComputeBounds()
					{
						Envelope ^bounds = nullptr;
						for (IEnumerator ^i = ChildBoundables->GetEnumerator(); i->MoveNext();)
						{
							IBoundable ^childBoundable = safe_cast<IBoundable^>(i->Current);
							if (bounds == nullptr)
							{
								 bounds = gcnew Envelope(safe_cast<Envelope^>(childBoundable->Bounds));
							}
							else
							{
								bounds->ExpandToInclude(safe_cast<Envelope^>(childBoundable->Bounds));
							}
						}
						return bounds;
					}

					STRtree::AnonymousIntersectsOpImpl::AnonymousIntersectsOpImpl(STRtree ^container)
					{
						this->container = container;
					}

					bool STRtree::AnonymousIntersectsOpImpl::Intersects(Object ^aBounds, Object ^bBounds)
					{
						return (safe_cast<Envelope^>(aBounds))->Intersects(safe_cast<Envelope^>(bBounds));
					}

					STRtree::STRtree() : STRtree(10)
					{
					}

					STRtree::STRtree(int nodeCapacity) : AbstractSTRtree(nodeCapacity)
					{
					}

					double STRtree::Avg(double a, double b)
					{
						return (a + b) / 2;
					}

					double STRtree::CentreX(IEnvelope ^e)
					{
						return Avg(e->Minimum.X, e->Maximum.X);
					}

					double STRtree::CentreY(IEnvelope ^e)
					{
						return Avg(e->Minimum.Y, e->Maximum.Y);
					}

					IList ^STRtree::CreateParentBoundables(IList ^childBoundables, int newLevel)
					{
						Assert::IsTrue(childBoundables->Count != 0);
						int minLeafCount = safe_cast<int>(Math::Ceiling((childBoundables->Count / safe_cast<double>(NodeCapacity))));
						ArrayList ^sortedChildBoundables = gcnew ArrayList(childBoundables);
						sortedChildBoundables->Sort(gcnew AnonymousXComparerImpl(this));
						array<IList^> ^verticalSlices = VerticalSlices(sortedChildBoundables, safe_cast<int>(Math::Ceiling(Math::Sqrt(minLeafCount))));
						IList ^tempList = CreateParentBoundablesFromVerticalSlices(verticalSlices, newLevel);
						return tempList;
					}

					IList ^STRtree::CreateParentBoundablesFromVerticalSlices(array<IList^> ^verticalSlices, int newLevel)
					{
						Assert::IsTrue(verticalSlices->Length > 0);
						IList ^parentBoundables = gcnew ArrayList();
						for (int i = 0; i < verticalSlices->Length; i++)
						{
							IList ^tempList = CreateParentBoundablesFromVerticalSlice(verticalSlices[i], newLevel);
							for each (Object ^o in tempList)
							{
								parentBoundables->Add(o);
							}
						}
						return parentBoundables;
					}

					IList ^STRtree::CreateParentBoundablesFromVerticalSlice(IList ^childBoundables, int newLevel)
					{
						return AbstractSTRtree::CreateParentBoundables(childBoundables, newLevel);
					}

					array<IList^> ^STRtree::VerticalSlices(IList ^childBoundables, int sliceCount)
					{
						int sliceCapacity = safe_cast<int>(Math::Ceiling(childBoundables->Count / safe_cast<double>(sliceCount)));
						array<IList^> ^slices = gcnew array<IList^>(sliceCount);
						IEnumerator ^i = childBoundables->GetEnumerator();
						for (int j = 0; j < sliceCount; j++)
						{
							slices[j] = gcnew ArrayList();
							int boundablesAddedToSlice = 0;
							/* 
							 *          Diego Guidi says:
							 *          the line below introduce an error: 
							 *          the first element at the iteration (not the first) is lost! 
							 *          This is simply a different implementation of Iteration in .NET against Java
							 */
							// while (i.MoveNext() && boundablesAddedToSlice < sliceCapacity)
							while (boundablesAddedToSlice < sliceCapacity && i->MoveNext())
							{
								IBoundable ^childBoundable = safe_cast<IBoundable^>(i->Current);
								slices[j]->Add(childBoundable);
								boundablesAddedToSlice++;
							}
						}
						return slices;
					}

					AbstractNode ^STRtree::CreateNode(int level)
					{
						return gcnew AnonymousAbstractNodeImpl(level);
					}

					IIntersectsOp ^STRtree::IntersectsOp::get()
					{
						return gcnew AnonymousIntersectsOpImpl(this);
					}

					void STRtree::Insert(IEnvelope ^itemEnv, Object ^item)
					{
						if (itemEnv->IsNull)
						{
							return;
						}
						AbstractSTRtree::Insert(itemEnv, item);
					}

					IList ^STRtree::Query(IEnvelope ^searchEnv)
					{
						//Yes this method does something. It specifies that the bounds is an
						//Envelope. super.query takes an object, not an Envelope. [Jon Aquino 10/24/2003]
						return AbstractSTRtree::Query(searchEnv);
					}

					void STRtree::Query(IEnvelope ^searchEnv, IItemVisitor ^visitor)
					{
						//Yes this method does something. It specifies that the bounds is an
						//Envelope. super.query takes an Object, not an Envelope. [Jon Aquino 10/24/2003]
						AbstractSTRtree::Query(searchEnv, visitor);
					}

					bool STRtree::Remove(IEnvelope ^itemEnv, Object ^item)
					{
						return AbstractSTRtree::Remove(itemEnv, item);
					}

					int STRtree::Count::get()
					{
						return AbstractSTRtree::Count;
					}

					int STRtree::Depth::get()
					{
						return AbstractSTRtree::Depth;
					}

					IComparer ^STRtree::GetComparer()
					{
						return gcnew AnonymousYComparerImpl(this);
					}
				}
			}
		}
	}
}
