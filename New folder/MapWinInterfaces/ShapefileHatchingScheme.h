#pragma once

#include <string>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class ShapefileFillStippleBreak; } }


namespace MapWindow
{
	namespace Interfaces
	{
		class ShapefileFillStippleScheme
		{
		public:
			long long FieldHandle = -1;
			long long LayerHandle = -1;

		private:
			System::Collections::Hashtable *ValueHatchMap = new System::Collections::Hashtable();

		public:
			virtual ~ShapefileFillStippleScheme()
			{
				delete ValueHatchMap;
			}

			void AddHatch(const std::wstring &Value, bool Transparent, System::Drawing::Color LineColor, MapWinGIS::tkFillStipple *Hatch);

			void AddHatch(const std::wstring &Value, ShapefileFillStippleBreak *Break);

			void RemoveHatch(const std::wstring &Value);

			void ClearHatches();

			ShapefileFillStippleBreak *GetHatch(const std::wstring &Value);

			System::Collections::IEnumerator *GetHatchesEnumerator();

			int NumHatches();
		};

		class ShapefileFillStippleBreak
		{
		public:
			std::wstring Value;
			bool Transparent = false;
			System::Drawing::Color LineColor;
			MapWinGIS::tkFillStipple *Hatch;

			virtual ~ShapefileFillStippleBreak()
			{
				delete Hatch;
			}

			ShapefileFillStippleBreak(const std::wstring &iValue, bool iTransparent, System::Drawing::Color iLineColor, MapWinGIS::tkFillStipple *iHatch);
		};
	}
}
