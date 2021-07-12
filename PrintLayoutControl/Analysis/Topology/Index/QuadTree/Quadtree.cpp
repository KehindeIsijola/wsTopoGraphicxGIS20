#include "Quadtree.h"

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

					Envelope ^Quadtree::EnsureExtent(Envelope ^itemEnv, double minExtent)
					{
						//The names "ensureExtent" and "minExtent" are misleading -- sounds like
						//this method ensures that the extents are greater than minExtent.
						//Perhaps we should rename them to "ensurePositiveExtent" and "defaultExtent".
						//[Jon Aquino]
						double minx = itemEnv->Minimum->X;
						double maxx = itemEnv->Maximum->X;
						double miny = itemEnv->Minimum->Y;
						double maxy = itemEnv->Maximum->Y;
						// has a non-zero extent
						if (minx != maxx && miny != maxy)
						{
							return itemEnv;
						}
						// pad one or both extents
						if (minx == maxx)
						{
							minx = minx - minExtent / 2.0;
							maxx = minx + minExtent / 2.0;
						}
						if (miny == maxy)
						{
							miny = miny - minExtent / 2.0;
							maxy = miny + minExtent / 2.0;
						}
						return gcnew Envelope(minx, maxx, miny, maxy);
					}

					Quadtree::Quadtree()
					{
						root = gcnew Root();
					}

					int Quadtree::Depth::get()
					{
						//I don't think it's possible for root to be null. Perhaps we should
						//remove the check. [Jon Aquino]
						//Or make an assertion [Jon Aquino 10/29/2003]
						if (root != nullptr)
						{
							return root->Depth;
						}
						return 0;
					}

					int Quadtree::Count::get()
					{
						if (root != nullptr)
						{
							return root->Count;
						}
						return 0;
					}

					void Quadtree::Insert(Envelope ^itemEnv, Object ^item)
					{
						CollectStats(itemEnv);
						Envelope ^insertEnv = EnsureExtent(itemEnv, minExtent);
						root->Insert(insertEnv, item);
					}

					bool Quadtree::Remove(Envelope ^itemEnv, Object ^item)
					{
						Envelope ^posEnv = EnsureExtent(itemEnv, minExtent);
						return root->Remove(posEnv, item);
					}

					Collections::IList ^Quadtree::Query(Envelope ^searchEnv)
					{
						/*
						* the items that are matched are the items in quads which
						* overlap the search envelope
						*/
						ArrayListVisitor ^visitor = gcnew ArrayListVisitor();
						Query(searchEnv, visitor);
						return visitor->Items;
					}

					void Quadtree::Query(Envelope ^searchEnv, IItemVisitor ^visitor)
					{
						/*
						* the items that are matched are the items in quads which
						* overlap the search envelope
						*/
						root->Visit(searchEnv, visitor);
					}

					Collections::IList ^Quadtree::QueryAll()
					{
						Collections::IList ^foundItems = gcnew ArrayList();
						root->AddAllItems(foundItems);
						return foundItems;
					}

					void Quadtree::CollectStats(Envelope ^itemEnv)
					{
						double delX = itemEnv->Width;
						if (delX < minExtent && delX > 0.0)
						{
						minExtent = delX;
						}

						double delY = itemEnv->Width;
						if (delY < minExtent && delY > 0.0)
						{
						minExtent = delY;
						}
					}
				}
			}
		}
	}
}
