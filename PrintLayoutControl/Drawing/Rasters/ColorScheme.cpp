#include "ColorScheme.h"
#include "ColorCategoryCollection.h"
#include "../ILegendItem.h"
#include "RasterEditorSettings.h"
#include "../Vectors/Statistics.h"
#include "ColorCategory.h"
#include "IColorCategory.h"
#include "../ICategory.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ColorScheme::ColorScheme()
		{
			_categories = gcnew ColorCategoryCollection(this);
			_opacity = 1;
			EditorSettings = gcnew RasterEditorSettings();
		}

		int ColorScheme::ByteRange(double value)
		{
			int rounded = safe_cast<int>(Math::Round(value));
			if (rounded > 255)
			{
				return 255;
			}
			if (rounded < 0)
			{
				return 0;
			}
			return rounded;
		}

		void ColorScheme::ApplyScheme(ColorSchemes scheme, IRaster ^raster)
		{
			GetValues(raster);
			double min = Statistics->Minimum;
			double max = Statistics->Maximum;

			if (Categories == nullptr)
			{
				Categories = gcnew ColorCategoryCollection(this);
			}
			int alpha = ByteRange(Convert::ToInt32(_opacity * 255.0F));
			// this part should be overridden in the type specific version

			Categories->Clear();
			IColorCategory ^low = gcnew ColorCategory(min, (min + max) / 2);
			low->Range->MaxIsInclusive = true;
			IColorCategory ^high = gcnew ColorCategory((min + max) / 2, max);
			high->Range->MaxIsInclusive = true;
			low->ApplyMinMax(EditorSettings);
			high->ApplyMinMax(EditorSettings);
			Categories->Add(low);
			Categories->Add(high);
			switch (scheme)
			{
				case ColorSchemes::Summer_Mountains:
					low->LowColor = Color::FromArgb(alpha, 10, 100, 10);
					low->HighColor = Color::FromArgb(alpha, 153, 125, 25);
					high->LowColor = Color::FromArgb(alpha, 153, 125, 25);
					high->HighColor = Color::FromArgb(alpha, 255, 255, 255);
					break;
				case ColorSchemes::FallLeaves:
					low->LowColor = Color::FromArgb(alpha, 10, 100, 10);
					low->HighColor = Color::FromArgb(alpha, 199, 130, 61);
					high->LowColor = Color::FromArgb(alpha, 199, 130, 61);
					high->HighColor = Color::FromArgb(alpha, 241, 220, 133);
					break;
				case ColorSchemes::Desert:
					low->LowColor = Color::FromArgb(alpha, 211, 206, 97);
					low->HighColor = Color::FromArgb(alpha, 139, 120, 112);
					high->LowColor = Color::FromArgb(alpha, 139, 120, 112);
					high->HighColor = Color::FromArgb(alpha, 255, 255, 255);
					break;
				case ColorSchemes::Glaciers:
					low->LowColor = Color::FromArgb(alpha, 105, 171, 224);
					low->HighColor = Color::FromArgb(alpha, 162, 234, 240);
					high->LowColor = Color::FromArgb(alpha, 162, 234, 240);
					high->HighColor = Color::FromArgb(alpha, 255, 255, 255);
					break;
				case ColorSchemes::Meadow:
					low->LowColor = Color::FromArgb(alpha, 68, 128, 71);
					low->HighColor = Color::FromArgb(alpha, 43, 91, 30);
					high->LowColor = Color::FromArgb(alpha, 43, 91, 30);
					high->HighColor = Color::FromArgb(alpha, 167, 220, 168);
					break;
				case ColorSchemes::Valley_Fires:
					low->LowColor = Color::FromArgb(alpha, 164, 0, 0);
					low->HighColor = Color::FromArgb(alpha, 255, 128, 64);
					high->LowColor = Color::FromArgb(alpha, 255, 128, 64);
					high->HighColor = Color::FromArgb(alpha, 255, 255, 191);
					break;
				case ColorSchemes::DeadSea:
					low->LowColor = Color::FromArgb(alpha, 51, 137, 208);
					low->HighColor = Color::FromArgb(alpha, 226, 227, 166);
					high->LowColor = Color::FromArgb(alpha, 226, 227, 166);
					high->HighColor = Color::FromArgb(alpha, 151, 146, 117);
					break;
				case ColorSchemes::Highway:
					low->LowColor = Color::FromArgb(alpha, 51, 137, 208);
					low->HighColor = Color::FromArgb(alpha, 214, 207, 124);
					high->LowColor = Color::FromArgb(alpha, 214, 207, 124);
					high->HighColor = Color::FromArgb(alpha, 54, 152, 69);
					break;
				default:
					break;

			}

			OnItemChanged(this);
		}

		ICategory ^ColorScheme::CreateNewCategory(Color ^fillColor, double size)
		{
			return gcnew ColorCategory(nullptr, nullptr, fillColor, fillColor);
		}

		void ColorScheme::CreateCategories(IRaster ^raster)
		{
			GetValues(raster);
			CreateBreakCategories();
			OnItemChanged(this);
		}

		void ColorScheme::GetValues(IRaster ^raster)
		{
			Values = raster->GetRandomValues(EditorSettings->MaxSampleCount);
			Statistics->Calculate(Values);
		}

		float ColorScheme::Opacity::get()
		{
			return _opacity;
		}

		void ColorScheme::Opacity::set(float value)
		{
			_opacity = value;
		}

		ColorCategoryCollection ^ColorScheme::Categories::get()
		{
			return _categories;
		}

		void ColorScheme::Categories::set(ColorCategoryCollection ^value)
		{
			if (_categories != nullptr)
			{
				_categories->Scheme = nullptr;
			}
			_categories = value;
			if (_categories != nullptr)
			{
				_categories->Scheme = this;
			}
		}

		RasterEditorSettings ^ColorScheme::EditorSettings::get()
		{
			return dynamic_cast<RasterEditorSettings^>(Scheme::EditorSettings);
		}

		void ColorScheme::EditorSettings::set(RasterEditorSettings ^value)
		{
			Scheme::EditorSettings = value;
		}

		ICategory ^ColorScheme::CreateRandomCategory()
		{
			Random ^rnd = gcnew Random(DateTime::Now.Millisecond);
			return CreateNewCategory(CreateRandomColor(rnd), 20);
		}

		void ColorScheme::OnSetParentItem(ILegendItem ^value)
		{
			Scheme::OnSetParentItem(value);
			_categories->UpdateItemParentPointers();
		}

		void ColorScheme::DrawCategory(int index, Graphics ^g, Rectangle ^bounds)
		{
			_categories[index].LegendSymbol_Painted(g, bounds);
		}

		void ColorScheme::AddCategory(ICategory ^category)
		{
			IColorCategory ^cc = dynamic_cast<IColorCategory^>(category);
			if (cc != nullptr)
			{
				_categories->Add(cc);
			}
		}

		bool ColorScheme::DecreaseCategoryIndex(ICategory ^category)
		{
			IColorCategory ^cc = dynamic_cast<IColorCategory^>(category);
			return cc != nullptr && _categories->DecreaseIndex(cc);
		}

		void ColorScheme::RemoveCategory(ICategory ^category)
		{
			IColorCategory ^cc = dynamic_cast<IColorCategory^>(category);
			if (cc != nullptr)
			{
				_categories->Remove(cc);
			}
		}

		void ColorScheme::InsertCategory(int index, ICategory ^category)
		{
			IColorCategory ^cc = dynamic_cast<IColorCategory^>(category);
			if (cc != nullptr)
			{
				_categories->Insert(index, cc);
			}
		}

		bool ColorScheme::IncreaseCategoryIndex(ICategory ^category)
		{
			IColorCategory ^cc = dynamic_cast<IColorCategory^>(category);
			return cc != nullptr && _categories->IncreaseIndex(cc);
		}

		void ColorScheme::SuspendEvents()
		{
			_categories->SuspendEvents();
		}

		void ColorScheme::ResumeEvents()
		{
			_categories->ResumeEvents();
		}

		void ColorScheme::ClearCategories()
		{
			_categories->Clear();
		}
	}
}
