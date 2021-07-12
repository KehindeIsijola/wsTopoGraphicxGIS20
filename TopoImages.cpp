#include "TopoImages.h"

namespace TopoGraphicxGIS
{
	using namespace System;

	Images::Images()
	{
	}

	System::Resources::ResourceManager ^Images::ResourceManager::get()
	{
		if (Object::ReferenceEquals(resourceMan, nullptr))
		{
			System::Resources::ResourceManager ^temp = gcnew System::Resources::ResourceManager("TopoGraphicxGIS.Images", Images::typeid->Assembly);
			resourceMan = temp;
		}
		return resourceMan;
	}

	System::Globalization::CultureInfo ^Images::Culture::get()
	{
		return resourceCulture;
	}

	void Images::Culture::set(System::Globalization::CultureInfo ^value)
	{
		resourceCulture = value;
	}

	System::Drawing::Icon ^Images::ActivePlugin::get()
	{
		Object ^obj = ResourceManager->GetObject("ActivePlugin", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::add::get()
	{
		Object ^obj = ResourceManager->GetObject("add", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::AddLayer::get()
	{
		Object ^obj = ResourceManager->GetObject("AddLayer", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::Angle::get()
	{
		Object ^obj = ResourceManager->GetObject("Angle", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::Apple::get()
	{
		Object ^obj = ResourceManager->GetObject("Apple", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::calculator::get()
	{
		Object ^obj = ResourceManager->GetObject("calculator", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::Camera::get()
	{
		Object ^obj = ResourceManager->GetObject("Camera", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::Caution::get()
	{
		Object ^obj = ResourceManager->GetObject("Caution", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::Checked::get()
	{
		Object ^obj = ResourceManager->GetObject("Checked", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::color_scheme::get()
	{
		Object ^obj = ResourceManager->GetObject("color_scheme", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::Copy::get()
	{
		Object ^obj = ResourceManager->GetObject("Copy", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::delete_Renamed::get()
	{
		Object ^obj = ResourceManager->GetObject("delete", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::Dice::get()
	{
		Object ^obj = ResourceManager->GetObject("Dice", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::down::get()
	{
		Object ^obj = ResourceManager->GetObject("down", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::DropDown::get()
	{
		Object ^obj = ResourceManager->GetObject("DropDown", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::Error::get()
	{
		Object ^obj = ResourceManager->GetObject("Error", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::file_close::get()
	{
		Object ^obj = ResourceManager->GetObject("file_close", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::file_new::get()
	{
		Object ^obj = ResourceManager->GetObject("file_new", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::file_saveas::get()
	{
		Object ^obj = ResourceManager->GetObject("file_saveas", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::FolderOpen::get()
	{
		Object ^obj = ResourceManager->GetObject("FolderOpen", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::Hammer::get()
	{
		Object ^obj = ResourceManager->GetObject("Hammer", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::HammerSmall::get()
	{
		Object ^obj = ResourceManager->GetObject("HammerSmall", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::InactivePlugin::get()
	{
		Object ^obj = ResourceManager->GetObject("InactivePlugin", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::info::get()
	{
		Object ^obj = ResourceManager->GetObject("info", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::Label::get()
	{
		Object ^obj = ResourceManager->GetObject("Label", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::layer_add::get()
	{
		Object ^obj = ResourceManager->GetObject("layer_add", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::Layers::get()
	{
		Object ^obj = ResourceManager->GetObject("Layers", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::layout_zoom_full_extent::get()
	{
		Object ^obj = ResourceManager->GetObject("layout_zoom_full_extent", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::layout_zoom_in::get()
	{
		Object ^obj = ResourceManager->GetObject("layout_zoom_in", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::layout_zoom_out::get()
	{
		Object ^obj = ResourceManager->GetObject("layout_zoom_out", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::Legend::get()
	{
		Object ^obj = ResourceManager->GetObject("Legend", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::LinkData::get()
	{
		Object ^obj = ResourceManager->GetObject("LinkData", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::map::get()
	{
		Object ^obj = ResourceManager->GetObject("map", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::TopoGraphicxGISLogoPale::get()
	{
		Object ^obj = ResourceManager->GetObject("TopoGraphicxGISLogoPale", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::mnuLayerAdd::get()
	{
		Object ^obj = ResourceManager->GetObject("mnuLayerAdd", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::mnuLayerClear::get()
	{
		Object ^obj = ResourceManager->GetObject("mnuLayerClear", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::NewModel::get()
	{
		Object ^obj = ResourceManager->GetObject("NewModel", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::NewShape::get()
	{
		Object ^obj = ResourceManager->GetObject("NewShape", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::NewShapefile::get()
	{
		Object ^obj = ResourceManager->GetObject("NewShapefile", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::NorthArrow::get()
	{
		Object ^obj = ResourceManager->GetObject("NorthArrow", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::PageSetup::get()
	{
		Object ^obj = ResourceManager->GetObject("PageSetup", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::Pan::get()
	{
		Object ^obj = ResourceManager->GetObject("Pan", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::PanMap::get()
	{
		Object ^obj = ResourceManager->GetObject("PanMap", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::PluginSubmenu::get()
	{
		Object ^obj = ResourceManager->GetObject("PluginSubmenu", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::Points::get()
	{
		Object ^obj = ResourceManager->GetObject("Points", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::printer::get()
	{
		Object ^obj = ResourceManager->GetObject("printer", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::printer_icon::get()
	{
		Object ^obj = ResourceManager->GetObject("printer_icon", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::Rectangle::get()
	{
		Object ^obj = ResourceManager->GetObject("Rectangle", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::redbluearrows::get()
	{
		Object ^obj = ResourceManager->GetObject("redbluearrows", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::refresh::get()
	{
		Object ^obj = ResourceManager->GetObject("refresh", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::reverse::get()
	{
		Object ^obj = ResourceManager->GetObject("reverse", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::reverse3::get()
	{
		Object ^obj = ResourceManager->GetObject("reverse3", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::RunModel::get()
	{
		Object ^obj = ResourceManager->GetObject("RunModel", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::save::get()
	{
		Object ^obj = ResourceManager->GetObject("save", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::ScaleBar::get()
	{
		Object ^obj = ResourceManager->GetObject("ScaleBar", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::script::get()
	{
		Object ^obj = ResourceManager->GetObject("script", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::select::get()
	{
		Object ^obj = ResourceManager->GetObject("select", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::select_all::get()
	{
		Object ^obj = ResourceManager->GetObject("select_all", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::select_none::get()
	{
		Object ^obj = ResourceManager->GetObject("select_none", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::table::get()
	{
		Object ^obj = ResourceManager->GetObject("table", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::table_edit::get()
	{
		Object ^obj = ResourceManager->GetObject("table_edit", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::table_edit1::get()
	{
		Object ^obj = ResourceManager->GetObject("table_edit1", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::text::get()
	{
		Object ^obj = ResourceManager->GetObject("text", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::Unchecked::get()
	{
		Object ^obj = ResourceManager->GetObject("Unchecked", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::up::get()
	{
		Object ^obj = ResourceManager->GetObject("up", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::valid::get()
	{
		Object ^obj = ResourceManager->GetObject("valid", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::zoom::get()
	{
		Object ^obj = ResourceManager->GetObject("zoom", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Icon ^Images::zoom_full_extent::get()
	{
		Object ^obj = ResourceManager->GetObject("zoom_full_extent", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::zoom_in::get()
	{
		Object ^obj = ResourceManager->GetObject("zoom_in", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Icon ^Images::zoom_out::get()
	{
		Object ^obj = ResourceManager->GetObject("zoom_out", resourceCulture);
		return (safe_cast<System::Drawing::Icon^>(obj));
	}

	System::Drawing::Bitmap ^Images::ZoomFullMap::get()
	{
		Object ^obj = ResourceManager->GetObject("ZoomFullMap", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::ZoomFullView::get()
	{
		Object ^obj = ResourceManager->GetObject("ZoomFullView", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::ZoomInMap::get()
	{
		Object ^obj = ResourceManager->GetObject("ZoomInMap", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}

	System::Drawing::Bitmap ^Images::ZoomOutMap::get()
	{
		Object ^obj = ResourceManager->GetObject("ZoomOutMap", resourceCulture);
		return (safe_cast<System::Drawing::Bitmap^>(obj));
	}
}
