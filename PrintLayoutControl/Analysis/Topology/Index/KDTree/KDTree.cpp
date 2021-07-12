#include "KDTree.h"
#include "KDNode.h"
#include "KeySizeException.h"
#include "HPoint.h"
#include "KeyMissingException.h"
#include "NeighborsOutOfRangeException.h"
#include "NearestNeighborList.h"
#include "HRect.h"
#include "FarthestNeighborList.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace KDTree
			{

				KDTree::KDTree(int k)
				{
					if (k < 0)
					{
						throw gcnew NegativeArgumentException("k");
					}
					_k = k;
					_root = nullptr;
				}

				void KDTree::Insert(array<double> ^key, Object ^value)
				{
					if (key->Length != _k)
					{
						throw gcnew KeySizeException();
					}

					_root = KdNode::Insert(gcnew HPoint(key), value, _root, 0, _k);

					_count++;
				}

				Object ^KDTree::Search(array<double> ^key)
				{

					if (key->Length != _k)
					{
						throw gcnew KeySizeException();
					}

					KdNode ^kd = KdNode::Search(gcnew HPoint(key), _root, _k);

					return (kd == nullptr ? nullptr : kd->_v);
				}

				void KDTree::Delete(array<double> ^key)
				{

					if (key->Length != _k)
					{
						throw gcnew KeySizeException();
					}

					KdNode ^t = KdNode::Search(gcnew HPoint(key), _root, _k);

					if (t == nullptr)
					{
						throw gcnew KeyMissingException();
					}

					t->IsDeleted = true;

					_count--;

				}

				Object ^KDTree::Nearest(array<double> ^key)
				{

					array<Object^> ^neighbors = Nearest(key, 1);
					return neighbors[0];
				}

				array<Object^> ^KDTree::Nearest(array<double> ^key, int numNeighbors)
				{

					if (numNeighbors < 0 || numNeighbors > _count)
					{
						throw gcnew NeighborsOutOfRangeException();
					}

					if (key->Length != _k)
					{
						throw gcnew KeySizeException();
					}


					array<Object^> ^neighbors = gcnew array<Object^>(numNeighbors);
					NearestNeighborList ^nnl = gcnew NearestNeighborList(numNeighbors);

					// initial call is with infinite hyper-rectangle and max distance
					HRect ^hr = HRect::InfiniteHRect(key->Length);
					double max_dist_sqd = 1.79769e+30; //Double.MaxValue;
					HPoint ^keyp = gcnew HPoint(key);

					KdNode::Nnbr(_root, keyp, hr, max_dist_sqd, 0, _k, nnl);

					for (int i = 0; i < numNeighbors; ++i)
					{
						KdNode ^kd = safe_cast<KdNode^>(nnl->RemoveHighest());
						neighbors[numNeighbors - i - 1] = kd->_v;
					}

					return neighbors;
				}

				Object ^KDTree::Farthest(array<double> ^key)
				{
					array<Object^> ^neighbors = Farthest(key, 1);
					return neighbors[0];
				}

				array<Object^> ^KDTree::Farthest(array<double> ^key, int numNeighbors)
				{
					if (numNeighbors < 0 || numNeighbors > _count)
					{
						throw gcnew NeighborsOutOfRangeException();
					}

					if (key->Length != _k)
					{
						throw gcnew KeySizeException();
					}


					array<Object^> ^neighbors = gcnew array<Object^>(numNeighbors);
					FarthestNeighborList ^fnl = gcnew FarthestNeighborList(numNeighbors);

					// initial call is with infinite hyper-rectangle and max distance
					HRect ^hr = HRect::InfiniteHRect(key->Length);
					//double max_dist_sqd = 1.79769e+30;//Double.MaxValue;
					HPoint ^keyp = gcnew HPoint(key);
					KdNode::FarthestNeighbor(_root, keyp, hr, 0, 0, _k, fnl);
					//KDNode.nnbr(_root, keyp, hr, max_dist_sqd, 0, _k, nnl);

					for (int i = 0; i < numNeighbors; ++i)
					{
						KdNode ^kd = safe_cast<KdNode^>(fnl->RemoveFarthest());
						neighbors[numNeighbors - i - 1] = kd->_v;
					}

					return neighbors;
				}

				array<Object^> ^KDTree::SearchRange(array<double> ^lowKey, array<double> ^highKey)
				{

					if (lowKey->Length != highKey->Length)
					{
						throw gcnew KeySizeException();
					}

					 if (lowKey->Length != _k)
					 {
						 throw gcnew KeySizeException();
					 }

					List<KdNode^> ^v = gcnew List<KdNode^>();

					KdNode::SearchRange(gcnew HPoint(lowKey), gcnew HPoint(highKey), _root, 0, _k, v);
					array<Object^> ^o = gcnew array<Object^>(v->Count);
					for (int i = 0; i < v->Count; ++i)
					{
						KdNode ^n = v[i];
						o[i] = n->_v;
					}
					return o;

				}

				String ^KDTree::ToString()
				{
					return _root->ToString(0);
				}

				int KDTree::Count::get()
				{
					return _count;
				}

				int KDTree::K::get()
				{
					return _k;
				}
			}
		}
	}
}
