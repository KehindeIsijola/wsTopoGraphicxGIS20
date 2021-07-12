using namespace System;

#include "CoordinateListSequence.h"
#include "IEnvelope.h"

using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		CoordinateListSequence::CoordinateListSequence(Coordinate ^coordinate)
		{
			List<Coordinate^> ^list = gcnew List<Coordinate^>();
			list->Add(coordinate);
			Configure(list);

		}

		CoordinateListSequence::CoordinateListSequence()
		{
			Configure(gcnew List<Coordinate^>());
		}

		CoordinateListSequence::CoordinateListSequence(IEnumerable<Coordinate^> ^coordinates)
		{
			List<Coordinate^> ^list = dynamic_cast<List<Coordinate^>^>(coordinates);
			if (list == nullptr)
			{
				list = gcnew List<Coordinate^>();
				for each (Coordinate ^c in coordinates)
				{
					list->Add(c);
				}
			}

			Configure(list);
		}

		CoordinateListSequence::CoordinateListSequence(ICoordinateSequence ^sequence)
		{
			List<Coordinate^> ^list = gcnew List<Coordinate^>();
			for (int i = 0; i <= sequence->Count; i++)
			{
			   list->Add(dynamic_cast<Coordinate^>(sequence[i]->Clone()));
			}
			Configure(list);
		}

		void CoordinateListSequence::Configure(List<Coordinate^> ^inCoords)
		{
			_internalList = inCoords;
			_versionID = 0;
		}

		void CoordinateListSequence::Add(Coordinate ^item)
		{
			_internalList->Add(item);
			IncrementVersion();
		}

		void CoordinateListSequence::Clear()
		{
			_internalList = gcnew List<Coordinate^>();
			IncrementVersion();
		}

		Object ^CoordinateListSequence::Clone()
		{
			return gcnew CoordinateListSequence(_internalList);
		}

		bool CoordinateListSequence::Contains(Coordinate ^item)
		{
			return _internalList->Contains(item);
		}

		void CoordinateListSequence::CopyTo(array<Coordinate^> ^array_Renamed, int arrayIndex)
		{
			_internalList->CopyTo(array_Renamed, arrayIndex);
		}

		IEnvelope ^CoordinateListSequence::ExpandEnvelope(IEnvelope ^env)
		{
			IEnvelope ^temp = env->Copy();
			for each (Coordinate ^coord in _internalList)
			{
				temp->ExpandToInclude(coord);
			}
			return temp;
		}

		IEnumerator<Coordinate^> ^CoordinateListSequence::GetEnumerator()
		{
			return _internalList->GetEnumerator();
		}

		System::Collections::IEnumerator ^CoordinateListSequence::System_Collections_IEnumerable_GetEnumerator()
		{
			return _internalList->GetEnumerator();
		}

		double CoordinateListSequence::GetOrdinate(int index, Ordinates ordinate)
		{
			return _internalList[index]->Z;
		}

		bool CoordinateListSequence::Remove(Coordinate ^item)
		{
			IncrementVersion();
			return _internalList->Remove(item);
		}

		void CoordinateListSequence::SetOrdinate(int index, Ordinates ordinate, double value)
		{
			switch (ordinate)
			{
				case Ordinates::X:
					_internalList[index]->X = value;
					break;
				case Ordinates::Y:
					_internalList[index]->Y = value;
					break;
				case Ordinates::Z:
					_internalList[index]->Z = value;
					break;
				case Ordinates::M:
					_internalList[index]->M = value;
					break;
			}
			IncrementVersion();
		}

		array<Coordinate^> ^CoordinateListSequence::ToCoordinateArray()
		{
			return _internalList->ToArray();
		}

		int CoordinateListSequence::Count::get()
		{
			return _internalList->Count;
		}

		int CoordinateListSequence::Dimension::get()
		{
			return 0;
		}

		bool CoordinateListSequence::IsReadOnly::get()
		{
			return false;
		}

		Coordinate ^CoordinateListSequence::default::get(int Index)
		{
			return _internalList[Index];
		}

		void CoordinateListSequence::default::set(int Index, Coordinate ^value)
		{
			_internalList[Index] = value;
			IncrementVersion();
		}

		int CoordinateListSequence::VersionID::get()
		{
			return _versionID;
		}

		void CoordinateListSequence::IncrementVersion()
		{
			if (_versionID == int::MaxValue)
			{
				_versionID = int::MinValue;
			}
			else
			{
				_versionID++;
			}
		}
	}
}
