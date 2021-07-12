#include "Label.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		Label ^Label::ToLineLabel(Label ^label)
		{
			Label ^lineLabel = gcnew Label(Locations::Null);
			for (int i = 0; i < 2; i++)
			{
				lineLabel->SetLocation(i, label->GetLocation(i));
			}
			return lineLabel;
		}

		Label::Label(Locations ^onLoc)
		{
			elt[0] = gcnew TopologyLocation(onLoc);
			elt[1] = gcnew TopologyLocation(onLoc);
		}

		Label::Label(int geomIndex, Locations ^onLoc)
		{
			elt[0] = gcnew TopologyLocation(Locations::Null);
			elt[1] = gcnew TopologyLocation(Locations::Null);
			elt[geomIndex]->SetLocation(onLoc);
		}

		Label::Label(Locations ^onLoc, Locations ^leftLoc, Locations ^rightLoc)
		{
			elt[0] = gcnew TopologyLocation(onLoc, leftLoc, rightLoc);
			elt[1] = gcnew TopologyLocation(onLoc, leftLoc, rightLoc);
		}

		Label::Label(int geomIndex, Locations ^onLoc, Locations ^leftLoc, Locations ^rightLoc)
		{
			elt[0] = gcnew TopologyLocation(Locations::Null, Locations::Null, Locations::Null);
			elt[1] = gcnew TopologyLocation(Locations::Null, Locations::Null, Locations::Null);
			elt[geomIndex]->SetLocations(onLoc, leftLoc, rightLoc);
		}

		Label::Label(int geomIndex, TopologyLocation ^gl)
		{

			elt[0] = gcnew TopologyLocation(gl->GetLocations());
			elt[1] = gcnew TopologyLocation(gl->GetLocations());
			elt[geomIndex]->SetLocations(gl);
		}

		Label::Label(Label ^lbl)
		{
			elt[0] = gcnew TopologyLocation(lbl->elt[0]);
			elt[1] = gcnew TopologyLocation(lbl->elt[1]);
		}

		void Label::Flip()
		{
			elt[0]->Flip();
			elt[1]->Flip();
		}

		Locations ^Label::GetLocation(int geomIndex, Positions posIndex)
		{
			return elt[geomIndex]->Get(posIndex);
		}

		Locations ^Label::GetLocation(int geomIndex)
		{
			return elt[geomIndex]->Get(Positions::On);
		}

		void Label::SetLocation(int geomIndex, Positions posIndex, Locations ^location)
		{
			elt[geomIndex]->SetLocation(posIndex, location);
		}

		void Label::SetLocation(int geomIndex, Locations ^location)
		{
			elt[geomIndex]->SetLocation(Positions::On, location);
		}

		void Label::SetAllLocations(int geomIndex, Locations ^location)
		{
			elt[geomIndex]->SetAllLocations(location);
		}

		void Label::SetAllLocationsIfNull(int geomIndex, Locations ^location)
		{
			elt[geomIndex]->SetAllLocationsIfNull(location);
		}

		void Label::SetAllLocationsIfNull(Locations ^location)
		{
			SetAllLocationsIfNull(0, location);
			SetAllLocationsIfNull(1, location);
		}

		void Label::Merge(Label ^lbl)
		{
			for (int i = 0; i < 2; i++)
			{
				if (elt[i] == nullptr && lbl->elt[i] != nullptr)
				{
					 elt[i] = gcnew TopologyLocation(lbl->elt[i]);
				}
				else
				{
					elt[i]->Merge(lbl->elt[i]);
				}
			}
		}

		void Label::SetGeometryLocation(int geomIndex, TopologyLocation ^tl)
		{
			if (tl == nullptr)
			{
				return;
			}
			elt[geomIndex]->SetLocations(tl);
		}

		int Label::GeometryCount::get()
		{
			int count = 0;
			if (!elt[0]->IsNull)
			{
				count++;
			}
			if (!elt[1]->IsNull)
			{
				count++;
			}
			return count;
		}

		bool Label::IsNull(int geomIndex)
		{
			return elt[geomIndex]->IsNull;
		}

		bool Label::IsAnyNull(int geomIndex)
		{
			return elt[geomIndex]->IsAnyNull;
		}

		bool Label::IsArea()
		{
			return elt[0]->IsArea || elt[1]->IsArea;
		}

		bool Label::IsArea(int geomIndex)
		{
			return elt[geomIndex]->IsArea;
		}

		bool Label::IsLine(int geomIndex)
		{
			return elt[geomIndex]->IsLine;
		}

		bool Label::IsEqualOnSide(Label ^lbl, int side)
		{
			return this->elt[0]->IsEqualOnSide(lbl->elt[0], side) && this->elt[1]->IsEqualOnSide(lbl->elt[1], side);
		}

		bool Label::AllPositionsEqual(int geomIndex, Locations ^loc)
		{
			return elt[geomIndex]->AllPositionsEqual(loc);
		}

		void Label::ToLine(int geomIndex)
		{
			if (elt[geomIndex]->IsArea)
			{
				elt[geomIndex] = gcnew TopologyLocation(elt[geomIndex]->GetLocations()[0]);
			}
		}

		String ^Label::ToString()
		{
			StringBuilder ^sb = gcnew StringBuilder();
			if (elt[0] != nullptr)
			{
				sb->Append("a:");
				sb->Append(elt[0]->ToString());
			}
			if (elt[1] != nullptr)
			{
				sb->Append(" b:");
				sb->Append(elt[1]->ToString());
			}
			return sb->ToString();
		}
	}
}
