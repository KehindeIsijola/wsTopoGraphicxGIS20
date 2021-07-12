#include "TopologyLocation.h"

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		TopologyLocation::TopologyLocation(array<Locations^> ^location)
		{
			Init(location->Length);
		}

		TopologyLocation::TopologyLocation(Locations ^on, Locations ^left, Locations ^right)
		{
			Init(3);
			location[safe_cast<int>(Positions::On)] = on;
			location[safe_cast<int>(Positions::Left)] = left;
			location[safe_cast<int>(Positions::Right)] = right;
		}

		TopologyLocation::TopologyLocation(Locations ^on)
		{
			Init(1);
			location[safe_cast<int>(Positions::On)] = on;
		}

		TopologyLocation::TopologyLocation(TopologyLocation ^gl)
		{
			Init(gl->location->Length);
			if (gl != nullptr)
			{
				for (int i = 0; i < location->Length; i++)
				{
					location[i] = gl->location[i];
				}
			}
		}

		void TopologyLocation::Init(int size)
		{
			location = gcnew array<Locations^>(size);
			SetAllLocations(Locations::Null);
		}

		Locations ^TopologyLocation::Get(Positions posIndex)
		{
			int index = safe_cast<int>(posIndex);
			if (index < location->Length)
			{
				return location[index];
			}
			return Locations::Null;
		}

		Locations ^TopologyLocation::default::get(Positions posIndex)
		{
			return Get(posIndex);
		}

		void TopologyLocation::default::set(Positions posIndex, Locations ^value)
		{
			SetLocation(posIndex, value);
		}

		bool TopologyLocation::IsNull::get()
		{
			for (int i = 0; i < location->Length; i++)
			{
				if (location[i] != Locations::Null)
				{
					return false;
				}
			}
			return true;
		}

		bool TopologyLocation::IsAnyNull::get()
		{
			for (int i = 0; i < location->Length; i++)
			{
				if (location[i] == Locations::Null)
				{
					return true;
				}
			}
			return false;
		}

		bool TopologyLocation::IsEqualOnSide(TopologyLocation ^le, int locIndex)
		{
			return location[locIndex] == le->location[locIndex];
		}

		bool TopologyLocation::IsArea::get()
		{
			return location->Length > 1;
		}

		bool TopologyLocation::IsLine::get()
		{
			return location->Length == 1;
		}

		void TopologyLocation::Flip()
		{
			if (location->Length <= 1)
			{
				return;
			}
			Locations ^temp = location[safe_cast<int>(Positions::Left)];
			location[safe_cast<int>(Positions::Left)] = location[safe_cast<int>(Positions::Right)];
			location[safe_cast<int>(Positions::Right)] = temp;
		}

		void TopologyLocation::SetAllLocations(Locations ^locValue)
		{
			for (int i = 0; i < location->Length; i++)
			{
				location[i] = locValue;
			}
		}

		void TopologyLocation::SetAllLocationsIfNull(Locations ^locValue)
		{
			for (int i = 0; i < location->Length; i++)
			{
				if (location[i] == Locations::Null)
				{
					location[i] = locValue;
				}
			}
		}

		void TopologyLocation::SetLocation(Positions locIndex, Locations ^locValue)
		{
			location[safe_cast<int>(locIndex)] = locValue;
		}

		void TopologyLocation::SetLocation(Locations ^locValue)
		{
			SetLocation(Positions::On, locValue);
		}

		array<Locations^> ^TopologyLocation::GetLocations()
		{
			return location;
		}

		void TopologyLocation::SetLocations(Locations ^on, Locations ^left, Locations ^right)
		{
			location[safe_cast<int>(Positions::On)] = on;
			location[safe_cast<int>(Positions::Left)] = left;
			location[safe_cast<int>(Positions::Right)] = right;
		}

		void TopologyLocation::SetLocations(TopologyLocation ^gl)
		{
			for (int i = 0; i < gl->location->Length; i++)
			{
				location[i] = gl->location[i];
			}
		}

		bool TopologyLocation::AllPositionsEqual(Locations ^loc)
		{
			for (int i = 0; i < location->Length; i++)
			{
				if (location[i] != loc)
				{
					return false;
				}
			}
			return true;
		}

		void TopologyLocation::Merge(TopologyLocation ^gl)
		{
			// if the src is an Area label & and the dest is not, increase the dest to be an Area
			if (gl->location->Length > location->Length)
			{
				array<Locations^> ^newLoc = gcnew array<Locations^>(3);
				newLoc[safe_cast<int>(Positions::On)] = location[safe_cast<int>(Positions::On)];
				newLoc[safe_cast<int>(Positions::Left)] = Locations::Null;
				newLoc[safe_cast<int>(Positions::Right)] = Locations::Null;
				location = newLoc;
			}
			for (int i = 0; i < location->Length; i++)
			{
				if (location[i] == Locations::Null && i < gl->location->Length)
				{
					location[i] = gl->location[i];
				}
			}
		}

		String ^TopologyLocation::ToString()
		{
			StringBuilder ^sb = gcnew StringBuilder();
			if (location->Length > 1)
			{
				sb->Append(Location::ToLocationSymbol(location[safe_cast<int>(Positions::Left)]));
			}
			sb->Append(Location::ToLocationSymbol(location[safe_cast<int>(Positions::On)]));
			if (location->Length > 1)
			{
				sb->Append(Location::ToLocationSymbol(location[safe_cast<int>(Positions::Right)]));
			}
			return sb->ToString();
		}
	}
}
