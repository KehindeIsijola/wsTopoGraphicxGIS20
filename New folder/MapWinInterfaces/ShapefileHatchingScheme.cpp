#include "ShapefileHatchingScheme.h"


namespace MapWindow
{
	namespace Interfaces
	{

		void ShapefileFillStippleScheme::AddHatch(const std::wstring &Value, bool Transparent, System::Drawing::Color LineColor, MapWinGIS::tkFillStipple *Hatch)
		{
			if (ValueHatchMap->Contains(Value))
			{
				ValueHatchMap[Value] = new ShapefileFillStippleBreak(Value, Transparent, LineColor, Hatch);
			}
			else
			{
				ShapefileFillStippleBreak tempVar(Value, Transparent, LineColor, Hatch);
				ValueHatchMap->Add(Value, &tempVar);
			}
		}

		void ShapefileFillStippleScheme::AddHatch(const std::wstring &Value, ShapefileFillStippleBreak *Break)
		{
			if (ValueHatchMap->Contains(Value))
			{
				ValueHatchMap[Value] = Break;
			}
			else
			{
				ValueHatchMap->Add(Value, Break);
			}
		}

		void ShapefileFillStippleScheme::RemoveHatch(const std::wstring &Value)
		{
			if (ValueHatchMap->Contains(Value))
			{
				ValueHatchMap->Remove(Value);
			}
		}

		void ShapefileFillStippleScheme::ClearHatches()
		{
			ValueHatchMap->Clear();
		}

		ShapefileFillStippleBreak *ShapefileFillStippleScheme::GetHatch(const std::wstring &Value)
		{
			if (ValueHatchMap->Contains(Value))
			{
				return std::any_cast<ShapefileFillStippleBreak*>(ValueHatchMap[Value]);
			}
			else
			{
				return nullptr;
			}
		}

		System::Collections::IEnumerator *ShapefileFillStippleScheme::GetHatchesEnumerator()
		{
			return ValueHatchMap->GetEnumerator();
		}

		int ShapefileFillStippleScheme::NumHatches()
		{
			return ValueHatchMap->Count;
		}

		ShapefileFillStippleBreak::ShapefileFillStippleBreak(const std::wstring &iValue, bool iTransparent, System::Drawing::Color iLineColor, MapWinGIS::tkFillStipple *iHatch)
		{
			Value = iValue;
			Transparent = iTransparent;
			LineColor = iLineColor;
			Hatch = iHatch;
		}
	}
}
