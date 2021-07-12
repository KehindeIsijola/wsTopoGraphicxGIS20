#include "PluginBase.h"

namespace MapWindow
{
	namespace Interfaces
	{

		std::wstring PluginBase::getAuthor() const
		{
			return this->getReferenceFile()->CompanyName;
		}

		std::wstring PluginBase::getBuildDate() const
		{
			return File::GetLastWriteTime(this->getReferenceAssembly()->Location).ToLongDateString();
		}

		std::wstring PluginBase::getDescription() const
		{
			return this->getReferenceFile()->Comments;
		}

		std::wstring PluginBase::getName() const
		{
			return this->getReferenceFile()->ProductName;
		}

		std::wstring PluginBase::getSerialNumber() const
		{
			return L"";
		}

		std::wstring PluginBase::getVersion() const
		{
			return this->getReferenceFile()->FileVersion;
		}

		IMapWin *PluginBase::getApp() const
		{
			return privateApp;
		}

		void PluginBase::setApp(IMapWin *value)
		{
			privateApp = value;
		}

		int PluginBase::getParentHandle() const
		{
			return privateParentHandle;
		}

		void PluginBase::setParentHandle(int value)
		{
			privateParentHandle = value;
		}

		Assembly *PluginBase::getReferenceAssembly() const
		{
			return this->GetType()->Assembly;
		}

		FileVersionInfo *PluginBase::getReferenceFile() const
		{
			return (this->_file != nullptr) ? this->_file : (this->_file = FileVersionInfo::GetVersionInfo(this->getReferenceAssembly()->Location));
		}

		void PluginBase::Initialize(IMapWin *app, int parentHandle)
		{
			this->setApp(app);
			this->setParentHandle(parentHandle);
			this->Initialize();
		}

		void PluginBase::ItemClicked(const std::wstring &itemName, bool &handled)
		{
		}

		void PluginBase::LayerRemoved(int handle)
		{
		}

		void PluginBase::LayerSelected(int handle)
		{
		}

		void PluginBase::LayersAdded(std::vector<Layer*> &layers)
		{
		}

		void PluginBase::LayersCleared()
		{
		}

		void PluginBase::LegendDoubleClick(int handle, ClickLocation location, bool &handled)
		{
		}

		void PluginBase::LegendMouseDown(int handle, int button, ClickLocation location, bool &handled)
		{
		}

		void PluginBase::LegendMouseUp(int handle, int button, ClickLocation location, bool &handled)
		{
		}

		void PluginBase::MapDragFinished(Rectangle bounds, bool &handled)
		{
		}

		void PluginBase::MapExtentsChanged()
		{
		}

		void PluginBase::MapMouseDown(int button, int shift, int x, int y, bool &handled)
		{
		}

		void PluginBase::MapMouseMove(int screenX, int screenY, bool &handled)
		{
		}

		void PluginBase::MapMouseUp(int button, int shift, int x, int y, bool &handled)
		{
		}

		void PluginBase::Message(const std::wstring &msg, bool &handled)
		{
		}

		void PluginBase::ProjectLoading(const std::wstring &projectFile, const std::wstring &settings)
		{
		}

		void PluginBase::ProjectSaving(const std::wstring &projectFile, std::wstring &settings)
		{
		}

		void PluginBase::ShapesSelected(int handle, SelectInfo *selectInfo)
		{
		}
	}
}
