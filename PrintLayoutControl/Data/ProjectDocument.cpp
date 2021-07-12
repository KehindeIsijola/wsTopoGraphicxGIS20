#include "ProjectDocument.h"
#include "ScaleBarInfo.h"
#include "StatusBarInfo.h"
#include "PluginInfo.h"
#include "TryXmlDocument.h"
#include "ScaleBarPositions.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Xml;
using namespace System::IO;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		ProjectDocument::ProjectDocument()
		{
			_plugins = gcnew List<PluginInfo^>();
			_applicationPlugins = gcnew List<PluginInfo^>();
			_doc = gcnew TryXmlDocument();

		}

		void ProjectDocument::Open(String ^filename)
		{

			_doc->Open(filename);

			Directory::SetCurrentDirectory(Path::GetDirectoryName(filename));

			// Main document Properties
			_name = _doc->ReadText("name");
			_type = _doc->ReadText("type");
			_version = _doc->ReadText("version");
			_configPath = _doc->ReadText("ConfigurationPath");
			_projection = _doc->ReadText("ProjectProjection");
			_mapUnits = _doc->ReadText("MapUnits");
			_backColor = _doc->ReadColor("ViewBackColor");
			_useDefaultBackColor = _doc->ReadBool("ViewBackColor_UseDefault");
			_scaleBar = gcnew ScaleBarInfo();
			_scaleBar->Visible = _doc->ReadBool("ShowFloatingScaleBar");
			_scaleBar->Position = safe_cast<ScaleBarPositions>(Enum::Parse(ScaleBarPositions::typeid, _doc->ReadText("FloatingScaleBarPosition")));
			_scaleBar->Unit = _doc->ReadText("FloatingScaleBarUnit");
			_scaleBar->ForeColor = _doc->ReadColor("FloatingScaleBarForecolor");
			_scaleBar->BackColor = _doc->ReadColor("FloatingScaleBarBackcolor");
			_resizeBehavior = safe_cast<ResizeBehaviors>(_doc->ReadInteger("MapResizeBehavior"));
			_statusBar->GetFromProjection = _doc->ReadBool("ShowStatusBarCoords_Projected");
			_statusBar->Alternate = _doc->ReadText("ShowStatusBarCoords_Alternate");

			if (_doc->NavigateToChild("Plugins"))
			{
				for each (XmlElement ^plugin in _doc->CurrentElement->ChildNodes)
				{
					PluginInfo ^pi = gcnew PluginInfo(plugin->GetAttribute("SettingsString"), plugin->GetAttribute("Key"));
					_plugins->Add(pi);
				}
				_doc->NavigateToParent();
			}
			if (_doc->NavigateToChild("ApplicationPlugins"))
			{
				for each (XmlElement ^plugin in _doc->CurrentElement->ChildNodes)
				{
					PluginInfo ^pi = gcnew PluginInfo(plugin->GetAttribute("SettingsString"), plugin->GetAttribute("Key"));
					_plugins->Add(pi);
				}
				_doc->NavigateToParent();
			}
			if (_doc->NavigateToChild("Extents"))
			{
				double xMin = _doc->ReadDouble("xMin");
				double xMax = _doc->ReadDouble("xMax");
				double yMin = _doc->ReadDouble("yMin");
				double yMax = _doc->ReadDouble("yMax");
				_extents = gcnew Envelope(xMin, xMax, yMin, yMax);
			}
		}

		List<PluginInfo^> ^ProjectDocument::ApplicationPlugins::get()
		{
			return _applicationPlugins;
		}

		void ProjectDocument::ApplicationPlugins::set(List<PluginInfo^> ^value)
		{
			_applicationPlugins = value;
		}

		Color ProjectDocument::BackColor::get()
		{
			return _backColor;
		}

		void ProjectDocument::BackColor::set(Color value)
		{
			_backColor = value;
		}

		String ^ProjectDocument::ConfigurationPath::get()
		{
			return _configPath;
		}

		void ProjectDocument::ConfigurationPath::set(String ^value)
		{
			_configPath = value;
		}

		Envelope ^ProjectDocument::Extents::get()
		{
			return _extents;
		}

		void ProjectDocument::Extents::set(Envelope ^value)
		{
			_extents = value;
		}

		String ^ProjectDocument::MapUnits::get()
		{
			return _mapUnits;
		}

		void ProjectDocument::MapUnits::set(String ^value)
		{
			_mapUnits = value;
		}

		String ^ProjectDocument::Name::get()
		{
			return _name;
		}

		void ProjectDocument::Name::set(String ^value)
		{
			_name = value;
		}

		List<PluginInfo^> ^ProjectDocument::Plugins::get()
		{
			return _plugins;
		}

		void ProjectDocument::Plugins::set(List<PluginInfo^> ^value)
		{
			_plugins = value;
		}

		String ^ProjectDocument::Projection::get()
		{
			return _projection;
		}

		void ProjectDocument::Projection::set(String ^value)
		{
			_projection = value;
		}

		ResizeBehaviors ProjectDocument::ResizeBehavior::get()
		{
			return _resizeBehavior;
		}

		void ProjectDocument::ResizeBehavior::set(ResizeBehaviors value)
		{
			_resizeBehavior = value;
		}

		ScaleBarInfo ^ProjectDocument::ScaleBar::get()
		{
			return _scaleBar;
		}

		void ProjectDocument::ScaleBar::set(ScaleBarInfo ^value)
		{
			_scaleBar = value;
		}

		StatusBarInfo ^ProjectDocument::StatusBar::get()
		{
			return _statusBar;
		}

		void ProjectDocument::StatusBar::set(StatusBarInfo ^value)
		{
			_statusBar = value;
		}

		String ^ProjectDocument::Type::get()
		{
			return _type;
		}

		void ProjectDocument::Type::set(String ^value)
		{
			_type = value;
		}

		bool ProjectDocument::UseDefaultBackColor::get()
		{
			return _useDefaultBackColor;
		}

		void ProjectDocument::UseDefaultBackColor::set(bool value)
		{
			_useDefaultBackColor = value;
		}

		String ^ProjectDocument::Version::get()
		{
			return _version;
		}

		void ProjectDocument::Version::set(String ^value)
		{
			_version = value;
		}
	}
}
