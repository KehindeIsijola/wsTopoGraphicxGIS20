#include "KDNode.h"
#include "HPoint.h"
#include "KeyDuplicateException.h"
#include "HRect.h"
#include "NearestNeighborList.h"
#include "FarthestNeighborList.h"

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

				KdNode::KdNode(HPoint ^key, Object ^value)
				{

					_k = key;
					_v = value;
					_left = nullptr;
					_right = nullptr;
					_isDeleted = false;
				}

				String ^KdNode::ToString(int depth)
				{
					String ^s = _k + "  " + _v + (_isDeleted ? "*" : "");
					if (_left != nullptr)
					{
						s = s + "\n" + Pad(depth) + "L " + _left->ToString(depth + 1);
					}
					if (_right != nullptr)
					{
						s = s + "\n" + Pad(depth) + "R " + _right->ToString(depth + 1);
					}
					return s;
				}

				bool KdNode::IsDeleted::get()
				{
					return _isDeleted;
				}

				void KdNode::IsDeleted::set(bool value)
				{
					_isDeleted = value;
				}

				KdNode ^KdNode::Insert(HPoint ^key, Object ^value, KdNode ^t, int lev, int k)
				{
					if (t == nullptr)
					{
						t = gcnew KdNode(key, value);
					}

					else if (key->Equals(t->_k))
					{

						// "re-insert"
						if (t->IsDeleted)
						{
							t->IsDeleted = false;
							t->_v = value;
						}

						else
						{
							throw (gcnew KeyDuplicateException());
						}
					}

					else if (key[lev] > t->_k[lev])
					{
						t->_right = Insert(key, value, t->_right, (lev + 1) % k, k);
					}
					else
					{
						t->_left = Insert(key, value, t->_left, (lev + 1) % k, k);
					}

					return t;
				}

				KdNode ^KdNode::Search(HPoint ^key, KdNode ^t, int k)
				{

					for (int lev = 0; t != nullptr; lev = (lev + 1) % k)
					{
						if (!t->IsDeleted && key->Equals(t->_k))
						{
							return t;
						}
						t = key[lev] > t->_k[lev] ? t->_right : t->_left;
					}

					return nullptr;
				}

				void KdNode::SearchRange(HPoint ^lowk, HPoint ^uppk, KdNode ^t, int lev, int k, List<KdNode^> ^v)
				{

					if (t == nullptr)
					{
						return;
					}
					if (lowk[lev] <= t->_k[lev])
					{
						SearchRange(lowk, uppk, t->_left, (lev + 1) % k, k, v);
					}
					int j;
					for (j = 0; j < k && lowk[j] <= t->_k[j] && uppk[j] >= t->_k[j]; j++)
					{
					}
					if (j == k)
					{
						v->Add(t);
					}
					if (uppk[lev] > t->_k[lev])
					{
						SearchRange(lowk, uppk, t->_right, (lev + 1) % k, k, v);
					}
				}

				void KdNode::Nnbr(KdNode ^kd, HPoint ^target, HRect ^hr, double maxDistSqd, int lev, int k, NearestNeighborList ^nnl)
				{

					// 1. if kd is empty then set dist-sqd to infinity and exit.
					if (kd == nullptr)
					{
						return;
					}

					// 2. s := split field of kd
					int s = lev % k;

					// 3. pivot := dom-elt field of kd
					HPoint ^pivot = kd->_k;
					double pivotToTarget = HPoint::SquareDistance(pivot, target);

					// 4. Cut hr into to sub-hyperrectangles left-hr and right-hr.
					//    The cut plane is through pivot and perpendicular to the s
					//    dimension.
					HRect ^leftHr = hr; // optimize by not cloning
					HRect ^rightHr = hr->Copy();
					leftHr->_max[s] = pivot[s];
					rightHr->_min[s] = pivot[s];

					// 5. target-in-left := target_s <= pivot_s
					bool targetInLeft = target[s] < pivot[s];

					KdNode ^nearerKd;
					HRect ^nearerHr;
					KdNode ^furtherKd;
					HRect ^furtherHr;

					// 6. if target-in-left then
					//    6.1. nearer-kd := left field of kd and nearer-hr := left-hr
					//    6.2. further-kd := right field of kd and further-hr := right-hr
					if (targetInLeft)
					{
						nearerKd = kd->_left;
						nearerHr = leftHr;
						furtherKd = kd->_right;
						furtherHr = rightHr;
					}
					//
					// 7. if not target-in-left then
					//    7.1. nearer-kd := right field of kd and nearer-hr := right-hr
					//    7.2. further-kd := left field of kd and further-hr := left-hr
					else
					{
						nearerKd = kd->_right;
						nearerHr = rightHr;
						furtherKd = kd->_left;
						furtherHr = leftHr;
					}

					// 8. Recursively call Nearest Neighbor with paramters
					//    (nearer-kd, target, nearer-hr, max-dist-sqd), storing the
					//    results in nearest and dist-sqd
					Nnbr(nearerKd, target, nearerHr, maxDistSqd, lev + 1, k, nnl);

					double distSqd;

					if (!nnl->IsCapacityReached)
					{
						distSqd = 1.79769e+30; // Double.MaxValue;
					}
					else
					{
						distSqd = nnl->MaxPriority;
					}

					// 9. max-dist-sqd := minimum of max-dist-sqd and dist-sqd
					maxDistSqd = Math::Min(maxDistSqd, distSqd);

					// 10. A nearer point could only lie in further-kd if there were some
					//     part of further-hr within distance sqrt(max-dist-sqd) of
					//     target.  If this is the case then
					HPoint ^closest = furtherHr->Closest(target);
					if (HPoint::EuclideanDistance(closest, target) < Math::Sqrt(maxDistSqd))
					{

						// 10.1 if (pivot-target)^2 < dist-sqd then
						if (pivotToTarget < distSqd)
						{

							// 10.1.1 nearest := (pivot, range-elt field of kd)

							// 10.1.2 dist-sqd = (pivot-target)^2
							distSqd = pivotToTarget;

							// add to nnl
							if (!kd->IsDeleted)
							{
								nnl->Insert(kd, distSqd);
							}

							// 10.1.3 max-dist-sqd = dist-sqd
							// max_dist_sqd = dist_sqd;
							if (nnl->IsCapacityReached)
							{
								maxDistSqd = nnl->MaxPriority;
							}
							else
							{
								maxDistSqd = 1.79769e+30; //Double.MaxValue;
							}
						}

						// 10.2 Recursively call Nearest Neighbor with parameters
						//      (further-kd, target, further-hr, max-dist_sqd),
						//      storing results in temp-nearest and temp-dist-sqd
						Nnbr(furtherKd, target, furtherHr, maxDistSqd, lev + 1, k, nnl);
					   double tempDistSqd = nnl->MaxPriority;

						// 10.3 If tmp-dist-sqd < dist-sqd then
						if (tempDistSqd < distSqd)
						{

							// 10.3.1 nearest := temp_nearest and dist_sqd := temp_dist_sqd
							distSqd = tempDistSqd;
						}
					}

					// SDL: otherwise, current point is nearest
					else if (pivotToTarget < maxDistSqd)
					{
						distSqd = pivotToTarget;
					}
				}

				void KdNode::FarthestNeighbor(KdNode ^kd, HPoint ^target, HRect ^hr, double maxDistSqd, int lev, int k, FarthestNeighborList ^fnl)
				{

					// 1. if kd is empty then set dist-sqd to infinity and exit.
					if (kd == nullptr)
					{
						return;
					}

					// 2. s := split field of kd
					int s = lev % k;

					// 3. pivot := dom-elt field of kd
					HPoint ^pivot = kd->_k;
					double pivotToTarget = HPoint::SquareDistance(pivot, target);

					// 4. Cut hr into to sub-hyperrectangles left-hr and right-hr.
					//    The cut plane is through pivot and perpendicular to the s
					//    dimension.
					HRect ^leftHr = hr; // optimize by not cloning
					HRect ^rightHr = hr->Copy();
					leftHr->_max[s] = pivot[s];
					rightHr->_min[s] = pivot[s];

					// 5. target-in-left := target_s <= pivot_s
					bool targetInLeft = target[s] < pivot[s];

					KdNode ^nearerKd;
					HRect ^nearerHr;
					KdNode ^furtherKd;
					HRect ^furtherHr;

					// 6. if target-in-left then
					//    6.1. nearer-kd := left field of kd and nearer-hr := left-hr
					//    6.2. further-kd := right field of kd and further-hr := right-hr
					if (targetInLeft)
					{
						nearerKd = kd->_left;
						nearerHr = leftHr;
						furtherKd = kd->_right;
						furtherHr = rightHr;
					}
					//
					// 7. if not target-in-left then
					//    7.1. nearer-kd := right field of kd and nearer-hr := right-hr
					//    7.2. further-kd := left field of kd and further-hr := left-hr
					else
					{
						nearerKd = kd->_right;
						nearerHr = rightHr;
						furtherKd = kd->_left;
						furtherHr = leftHr;
					}

					// 8. Recursively call Nearest Neighbor with paramters
					//    (nearer-kd, target, nearer-hr, max-dist-sqd), storing the
					//    results in nearest and dist-sqd
					//FarthestNeighbor(nearer_kd, target, nearer_hr, max_dist_sqd, lev + 1, K, nnl);

					// This line changed by Ted Dunsford to attempt to find the farther point
					FarthestNeighbor(furtherKd, target, furtherHr, maxDistSqd, lev + 1, k, fnl);

					//KDNode nearest = (KDNode)nnl.Highest;
					double distSqd;

					if (!fnl->IsCapacityReached)
					{
						//dist_sqd = 1.79769e+30;// Double.MaxValue;
						distSqd = 0;
					}
					else
					{
						distSqd = fnl->MinimumPriority;
					}

					// 9. max-dist-sqd := minimum of max-dist-sqd and dist-sqd
					//max_dist_sqd = Math.Min(max_dist_sqd, dist_sqd);

					maxDistSqd = Math::Max(maxDistSqd, distSqd);

					// 10. A nearer point could only lie in further-kd if there were some
					//     part of further-hr within distance sqrt(max-dist-sqd) of
					//     target.  If this is the case then
					// HPoint closest = further_hr.Closest(target);
					HPoint ^furthest = nearerHr->Farthest(target);
					//if (HPoint.EuclideanDistance(closest, target) < Math.Sqrt(max_dist_sqd))
					if (HPoint::EuclideanDistance(furthest, target) > Math::Sqrt(maxDistSqd))
					{

						// 10.1 if (pivot-target)^2 < dist-sqd then
						if (pivotToTarget > distSqd)
						{

							// 10.1.1 nearest := (pivot, range-elt field of kd)
							//nearest = kd;

							// 10.1.2 dist-sqd = (pivot-target)^2
							distSqd = pivotToTarget;

							// add to nnl
							if (!kd->IsDeleted)
							{
								fnl->Insert(kd, distSqd);
							}

							// 10.1.3 max-dist-sqd = dist-sqd
							// max_dist_sqd = dist_sqd;
							if (fnl->IsCapacityReached)
							{
								maxDistSqd = fnl->MinimumPriority;
							}
							else
							{
								// max_dist_sqd = 1.79769e+30;//Double.MaxValue;
								maxDistSqd = 0;
							}
						}

						// 10.2 Recursively call Nearest Neighbor with parameters
						//      (further-kd, target, further-hr, max-dist_sqd),
						//      storing results in temp-nearest and temp-dist-sqd
						FarthestNeighbor(nearerKd, target, nearerHr, maxDistSqd, lev + 1, k, fnl);
						KdNode ^tempFarthest = safe_cast<KdNode^>(fnl->Farthest);
						double tempDistSqd = fnl->MinimumPriority;

						// 10.3 If tmp-dist-sqd < dist-sqd then
						if (tempDistSqd > distSqd)
						{

							// 10.3.1 nearest := temp_nearest and dist_sqd := temp_dist_sqd
							distSqd = tempDistSqd;
						}
					}

					// SDL: otherwise, current point is nearest
					else if (pivotToTarget < maxDistSqd)
					{
						distSqd = pivotToTarget;
					}
				}

				String ^KdNode::Pad(int n)
				{
					String ^s = "";
					for (int i = 0; i < n; ++i)
					{
						s += " ";
					}
					return s;
				}
			}
		}
	}
}
