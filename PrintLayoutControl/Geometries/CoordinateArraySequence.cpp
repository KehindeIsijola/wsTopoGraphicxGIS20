#include "Coordinate.h"
#include "CoordinateArraySequence.h"
#include "IEnvelope.h"
#include "CoordinateArraySequenceEnumerator.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		CoordinateArraySequence::CoordinateArraySequence()
		{
			array<Coordinate^> ^coords = gcnew array<Coordinate^>(1);
			coords[0] = gcnew Coordinate();
			Configure(coords);
		}

		CoordinateArraySequence::CoordinateArraySequence(Coordinate ^coordinate)
		{
			array<Coordinate^> ^coords = gcnew array<Coordinate^>(1);
			coords[0] = coordinate;
			Configure(coords);
		}

		CoordinateArraySequence::CoordinateArraySequence(IEnumerable<Coordinate^> ^coordinates)
		{
			List<Coordinate^> ^listcoords = gcnew List<Coordinate^>();
			for each (Coordinate ^c in coordinates)
			{
				listcoords->Add(c);
			}
			array<Coordinate^> ^coords = listcoords->ToArray();
			Configure(coords);
		}

		CoordinateArraySequence::CoordinateArraySequence(array<Coordinate^> ^coordinates)
		{
			array<Coordinate^> ^coords = coordinates;
			if (coordinates == nullptr)
			{
				coords = gcnew array<Coordinate^>(1);
				coords[0] = gcnew Coordinate();
			}
			Configure(coords);

		}

		CoordinateArraySequence::CoordinateArraySequence(int size)
		{
			array<Coordinate^> ^coords = gcnew array<Coordinate^>(size);

			for (int i = 0; i < size; i++)
			{
				coords[i] = gcnew Coordinate();
			}

			Configure(coords);
		}

		CoordinateArraySequence::CoordinateArraySequence(ICoordinateSequence ^coordSeq)
		{
			array<Coordinate^> ^coords = coordSeq != nullptr ? gcnew array<Coordinate^>(coordSeq->Count) : gcnew array<Coordinate^>(0);
			for (int i = 0; i < coords->Length; i++)
			{
				if (coordSeq != nullptr)
				{
					coords[i] = dynamic_cast<Coordinate^>(coordSeq[i]->Clone());
				}
			}
			Configure(coords);

		}

		void CoordinateArraySequence::Configure(array<Coordinate^> ^inCoords)
		{
			_coordinates = inCoords;
			_versionID = 0;
		}

		void CoordinateArraySequence::Add(Coordinate ^item)
		{
			array<Coordinate^> ^copy = gcnew array<Coordinate^>(_coordinates->Length + 1);
			_coordinates->CopyTo(copy, 0);
			copy[_coordinates->Length] = item;
			IncrementVersion();
		}

		void CoordinateArraySequence::Clear()
		{
			_coordinates = gcnew array<Coordinate^>(1);
			_coordinates[0] = gcnew Coordinate();
			IncrementVersion();
		}

		bool CoordinateArraySequence::Contains(Coordinate ^item)
		{
			for each (Coordinate ^coord in _coordinates)
			{
				if (coord == item)
				{
					return true;
				}
			}
			return false;
		}

		Object ^CoordinateArraySequence::Clone()
		{
			array<Coordinate^> ^cloneCoordinates = gcnew array<Coordinate^>(Count);
			for (int i = 0; i < _coordinates->Length; i++)
			{
				cloneCoordinates[i] = gcnew Coordinate(_coordinates[i]);
			}
			return gcnew CoordinateArraySequence(cloneCoordinates);
		}

		void CoordinateArraySequence::CopyTo(array<Coordinate^> ^array_Renamed, int arrayIndex)
		{
			_coordinates->CopyTo(array_Renamed, arrayIndex);
		}

		IEnvelope ^CoordinateArraySequence::ExpandEnvelope(IEnvelope ^env)
		{
			IEnvelope ^cEnv = env->Copy();
			for (int i = 0; i < _coordinates->Length; i++)
			{
				cEnv->ExpandToInclude(_coordinates[i]);
			}
			return cEnv;
		}

		IEnumerator<Coordinate^> ^CoordinateArraySequence::GetEnumerator()
		{
			return gcnew CoordinateArraySequenceEnumerator(_coordinates->GetEnumerator());
		}

		IEnumerator ^CoordinateArraySequence::IEnumerable_GetEnumerator()
		{
			return _coordinates->GetEnumerator();
		}

		double CoordinateArraySequence::GetOrdinate(int index, Ordinates ordinate)
		{
			switch (ordinate)
			{
				case Ordinates::X:
					return _coordinates[index]->X;
				case Ordinates::Y:
					return _coordinates[index]->Y;
				case Ordinates::Z:
					return _coordinates[index]->Z;
				default:
					return Double::NaN;

			}

		}

		bool CoordinateArraySequence::Remove(Coordinate ^item)
		{
			array<Coordinate^> ^copy = gcnew array<Coordinate^>(_coordinates->Length - 1);
			bool result = false;
			for (int i = 0; i < _coordinates->Length; i++)
			{
				// Only remove the first item that matches
				if (item == _coordinates[i] && result == false)
				{
					// We found the first match 
					result = true;
				}
				else
				{
					if (result)
					{
						// index is one off because we have removed a member
						copy[i - 1] = _coordinates[i];
					}
					else
					{
						copy[i] = _coordinates[i];
					}
				}
			}
			if (result)
			{
				_coordinates = copy;
			}
			return result;
		}

		void CoordinateArraySequence::SetOrdinate(int index, Ordinates ordinate, double value)
		{
			switch (ordinate)
			{
				case Ordinates::X:
					_coordinates[index]->X = value;
					break;
				case Ordinates::Y:
					_coordinates[index]->Y = value;
					break;
				case Ordinates::Z:
					_coordinates[index]->Z = value;
					break;
				case Ordinates::M:
					_coordinates[index]->M = value;
					break;
				default:
					throw gcnew ArgumentException("invalid ordinate index: " + ordinate);
			}
			IncrementVersion();
		}

		array<Coordinate^> ^CoordinateArraySequence::ToCoordinateArray()
		{
			return _coordinates;
		}

		String ^CoordinateArraySequence::ToString()
		{
			if (_coordinates->Length > 0)
			{
				StringBuilder ^strBuf = gcnew StringBuilder(17 * _coordinates->Length);
				strBuf->Append('(');
				strBuf->Append(_coordinates[0]);
				for (int i = 1; i < _coordinates->Length; i++)
				{
					strBuf->Append(", ");
					strBuf->Append(_coordinates[i]);
				}
				strBuf->Append(')');
				return strBuf->ToString();
			}
			return "()";
		}

		int CoordinateArraySequence::Count::get()
		{
			return _coordinates->Length;
		}

		int CoordinateArraySequence::Dimension::get()
		{
			return 3;
		}

		bool CoordinateArraySequence::IsReadOnly::get()
		{
			return false;
		}

		Coordinate ^CoordinateArraySequence::default::get(int Index)
		{
			return _coordinates[Index];
		}

		void CoordinateArraySequence::default::set(int Index, Coordinate ^value)
		{
			_coordinates[Index] = value;
			IncrementVersion();
		}

		int CoordinateArraySequence::VersionID::get()
		{
			return _versionID;
		}

		void CoordinateArraySequence::IncrementVersion()
		{
			if (_versionID == int::MaxValue)
			{
				_versionID = int::MinValue;
			}
			else
			{
				_versionID += 1;
			}
		}
	}
}
