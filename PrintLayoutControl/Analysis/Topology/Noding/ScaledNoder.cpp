#include "ScaledNoder.h"
#include "SegmentString.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				ScaledNoder::ScaledNoder(INoder ^noder, double scaleFactor) : ScaledNoder(noder, scaleFactor, 0, 0)
				{
				}

				ScaledNoder::ScaledNoder(INoder ^noder, double scaleFactor, double offsetX, double offsetY)
				{
					_offsetX = offsetX;
					_offsetY = offsetY;
					_noder = noder;
					_scaleFactor = scaleFactor;
					// no need to scale if input precision is already integral
					_isScaled = !IsIntegerPrecision;
				}

				bool ScaledNoder::IsIntegerPrecision::get()
				{
					return _scaleFactor == 1.0;
				}

				IList ^ScaledNoder::GetNodedSubstrings()
				{
					IList ^splitSS = _noder->GetNodedSubstrings();
					if (_isScaled)
					{
						Rescale(splitSS);
					}
					return splitSS;
				}

				void ScaledNoder::ComputeNodes(IList ^inputSegStrings)
				{
					IList ^intSegStrings = inputSegStrings;
					if (_isScaled)
					{
						intSegStrings = Scale(inputSegStrings);
					}
					_noder->ComputeNodes(intSegStrings);
				}

				IList ^ScaledNoder::Scale(ICollection ^segStrings)
				{
					return CollectionUtil::Transform(segStrings, gcnew MapWindow::Analysis::Topology::Utilities::CollectionUtil::FunctionDelegate<Object^>(this, &ScaledNoder::AnonymousMethod1));
				}

				Object ^ScaledNoder::AnonymousMethod1(Object ^obj)
				{
					SegmentString ^ss = safe_cast<SegmentString^>(obj);
					return gcnew SegmentString(Scale(ss->Coordinates), ss->Data);
				}

				array<Coordinate^> ^ScaledNoder::Scale(IList<Coordinate^> ^pts)
				{
					array<Coordinate^> ^roundPts = gcnew array<Coordinate^>(pts->Count);
					for (int i = 0; i < pts->Count; i++)
					{
						roundPts[i] = gcnew Coordinate(Math::Round((pts[i]->X - _offsetX) * _scaleFactor), Math::Round((pts[i]->Y - _offsetY) * _scaleFactor));
					}
					return roundPts;
				}

				void ScaledNoder::Rescale(ICollection ^segStrings)
				{
					CollectionUtil::Apply(segStrings, gcnew MapWindow::Analysis::Topology::Utilities::CollectionUtil::FunctionDelegate<Object^>(this, &ScaledNoder::AnonymousMethod2));
				}

				Object ^ScaledNoder::AnonymousMethod2(Object ^obj)
				{
					SegmentString ^ss = safe_cast<SegmentString^>(obj);
					Rescale(ss->Coordinates);
					return nullptr;
				}

				void ScaledNoder::Rescale(IList<Coordinate^> ^pts)
				{
					for (int i = 0; i < pts->Count; i++)
					{
						pts[i]->X = pts[i]->X / _scaleFactor + _offsetX;
						pts[i]->Y = pts[i]->Y / _scaleFactor + _offsetY;
					}
				}
			}
		}
	}
}
