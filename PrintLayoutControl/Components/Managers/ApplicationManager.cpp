#include "ApplicationManager.h"
#include "../Legend/ILegend.h"
#include "TokenManager.h"
#include "DataManager.h"
#include "PluginToken.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::ComponentModel::Design;
using namespace System::Windows::Forms;
using namespace System::Xml;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Map;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace TopoGraphicxGIS::Tools;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		Layout::LayoutControl ^ApplicationManager::LayoutControl::get()
		{
			return _layoutControl;
		}

		void ApplicationManager::LayoutControl::set(Layout::LayoutControl ^value)
		{
			_layoutControl = value;
		}

		ApplicationManager::ApplicationManager()
		{
			InitializeComponent();
			_directories = gcnew List<String^>();
			_geoPlugins = gcnew List<IMapPlugin^>();
			_directories->Add("Plugins");
			_dataManager = gcnew DataManager();
			loadTimer = gcnew Timer();
			loadTimer->Interval = 10;
			loadTimer->Start();
			loadTimer->Tick += gcnew EventHandler(this, &ApplicationManager::loadTimer_Tick);

		}

		void ApplicationManager::loadTimer_Tick(Object ^sender, EventArgs ^e)
		{
			loadTimer->Stop();
			OnLoad();

		}

		void ApplicationManager::OnLoad()
		{
			Update();

		}

		bool ApplicationManager::DesignModeEx::get()
		{
			return (GetService(IDesignerHost::typeid) != nullptr) || (LicenseManager::UsageMode == LicenseUsageMode::Designtime);
		}

		void ApplicationManager::Update()
		{

			_tokenManager = gcnew TokenManager();
			_tokenManager->Directories = _directories;
			_tokenManager->UpdateStore();
			if (_mainMenu != nullptr)
			{
				//ToolStripItem[] items = _mainMenu.Items.Find("Extensions", true);
				//ToolStripMenuItem mi = null;
				//if (items.Length > 0) mi = items[0] as ToolStripMenuItem;
				ToolStripMenuItem ^mi = dynamic_cast<ToolStripMenuItem^>(_mainMenu->Items->Add("Extensions"));
				ToolStripMenuItem ^pluginMenu = nullptr;
				if (mi != nullptr)
				{
					if (mi->DropDownItems->ContainsKey("Plug-ins"))
					{
						pluginMenu = dynamic_cast<ToolStripMenuItem^>(mi->DropDownItems["Plug-ins"]);
					}
					else
					{
						pluginMenu = dynamic_cast<ToolStripMenuItem^>(mi->DropDownItems->Add("Plug-ins"));
						if (pluginMenu != nullptr)
						{
							pluginMenu->Image = Images::PluginSubmenu::ToBitmap();
							pluginMenu->DisplayStyle = ToolStripItemDisplayStyle::ImageAndText;
						}
					}
				}


				//IMapPluginArgs args = new GeoPluginArgs(_map, _legend, _mainMenu, _toolStrip, _progressHandler, _geoPlugins, _toolStripContainer);
				for each (PluginToken ^token in _tokenManager->Tokens)
				{
					if (token->CanBecome(IMapPlugin::typeid))
					{
						ToolStripMenuItem ^tsmi = gcnew ToolStripMenuItem(token->Name);
						tsmi->Click += tsmi_Click;
						tsmi->Image = Images::InactivePlugin::ToBitmap();
						tsmi->DisplayStyle = ToolStripItemDisplayStyle::ImageAndText;
						tsmi->Tag = token;
						if (pluginMenu != nullptr)
						{
							pluginMenu->DropDownItems->Add(tsmi);
						}
						// Plugins don't activate right away.
					}
					else
					{
						// If it isn't a plug-in, it should be a provider, which should load.
						ActivateToken(token);
					}
				}

			}
		}

		void ApplicationManager::tsmi_Click(Object ^sender, EventArgs ^e)
		{
			ToolStripMenuItem ^tsmi = dynamic_cast<ToolStripMenuItem^>(sender);
			if (tsmi == nullptr)
			{
				return;
			}
			tsmi->Checked = !tsmi->Checked;
			PluginToken ^token = dynamic_cast<PluginToken^>(tsmi->Tag);
			if (tsmi->Checked)
			{
				tsmi->Image = Images::ActivePlugin::ToBitmap();
				if (token != nullptr)
				{
					token->Enabled = true;
					ActivateToken(token);
				}
			}
			else
			{
				tsmi->Image = Images::InactivePlugin::ToBitmap();
				if (token != nullptr)
				{
					token->Enabled = false;
					DeactivateToken(token);
				}
			}
		}

		void ApplicationManager::ActivateToken(PluginToken ^token)
		{
			IExtension ^ext;
			if (_activeTokens == nullptr)
			{
				_activeTokens = gcnew Dictionary<PluginToken^, IExtension^>();
			}
			if (_activeTokens->ContainsKey(token))
			{
				ext = _activeTokens[token];
			}
			else
			{
				ext = token->CreateInstance<IExtension^>();
				_activeTokens->Add(token, ext);
			}


			IMapPlugin ^gp = dynamic_cast<IMapPlugin^>(ext);
			if (gp != nullptr)
			{
				IMapPluginArgs ^args = gcnew GeoPluginArgs(_map, _legend, _mainMenu, _toolStrip, _progressHandler, _geoPlugins, _toolStripContainer);
				gp->Initialize(args);
				_geoPlugins->Add(gp);
			}

			ext->Activate();

		}

		void ApplicationManager::DeactivateToken(PluginToken ^token)
		{
			if (_activeTokens->ContainsKey(token))
			{
				IExtension ^ext = _activeTokens[token];
				ext->Deactivate();
				IMapPlugin ^pg = dynamic_cast<IMapPlugin^>(ext);
				if (pg != nullptr)
				{
					_geoPlugins->Remove(pg);
				}
			}
		}

		IMap ^ApplicationManager::Map::get()
		{
			return _map;
		}

		void ApplicationManager::Map::set(IMap ^value)
		{
			_map = value;
		}

		ILegend ^ApplicationManager::Legend::get()
		{
			return _legend;
		}

		void ApplicationManager::Legend::set(ILegend ^value)
		{
			_legend = value;
		}

		ToolStripContainer ^ApplicationManager::ToolStripContainer::get()
		{
			return _toolStripContainer;
		}

		void ApplicationManager::ToolStripContainer::set(ToolStripContainer ^value)
		{
			_toolStripContainer = value;
		}

		ToolManager ^ApplicationManager::ToolManager::get()
		{
			return _toolManager;
		}

		void ApplicationManager::ToolManager::set(ToolManager ^value)
		{
			_toolManager = value;
		}

		MenuStrip ^ApplicationManager::MainMenu::get()
		{
			return _mainMenu;
		}

		void ApplicationManager::MainMenu::set(MenuStrip ^value)
		{
			_mainMenu = value;
		}

		ToolStrip ^ApplicationManager::MainToolStrip::get()
		{
			return _toolStrip;
		}

		void ApplicationManager::MainToolStrip::set(ToolStrip ^value)
		{
			_toolStrip = value;
		}

		IProgressHandler ^ApplicationManager::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void ApplicationManager::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}

		List<IMapPlugin^> ^ApplicationManager::Plugins::get()
		{
			return _geoPlugins;
		}

		void ApplicationManager::Plugins::set(List<IMapPlugin^> ^value)
		{
			_geoPlugins = value;
		}

		List<String^> ^ApplicationManager::Directories::get()
		{
			return _directories;
		}

		void ApplicationManager::Directories::set(List<String^> ^value)
		{
			_directories = value;
		}

		TopoGraphicxGIS::Components::DataManager ^ApplicationManager::DataManager::get()
		{

			if (!_dataManager->DefaultDirectoryAdded && !DesignMode)
			{
				_dataManager->LoadDefaultDirectories();
			}
			return _dataManager;
		}

		void ApplicationManager::InitializeComponent()
		{
			components = gcnew Container();
		}

		void ApplicationManager::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}
	}
}
