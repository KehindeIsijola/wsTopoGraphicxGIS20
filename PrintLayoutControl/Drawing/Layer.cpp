#include "Layer.h"
#include "EnvelopeArgs.h"
#include "Vectors/FeatureLayerSelectionEventArgs.h"
#include "IFrame.h"
#include "IPropertyDialogProvider.h"
#include "SymbolModes.h"
#include "LegendType.h"
#include "Descriptor.h"
#include "ChangedObjectEventArgs.h"
#include "ILegendItem.h"
#include "Vectors/ISelection.h"
#include "Vectors/IFeatureLayer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Layer::Layer()
		{
		   // InitializeComponent();
			Configure();
		}

		Layer::Layer(ICollection<ILayer^> ^container)
		{

			if (container != nullptr)
			{
				container->Add(this);
			}
			Configure();
		}

		Layer::Layer(ICollection<ILayer^> ^container, IProgressHandler ^progressHandler)
		{
			_progressHandler = progressHandler;
			if (container != nullptr)
			{
				container->Add(this);
			}
			Configure();
		}

		void Layer::Configure()
		{
			_selectionEnabled = true;
			RenderableLegendItem::ContextMenuItems = gcnew List<MenuItem^>();
			RenderableLegendItem::ContextMenuItems->Add(gcnew MenuItem("Remove Layer", RemoveLayerClick));
			RenderableLegendItem::ContextMenuItems->Add(gcnew MenuItem("Zoom to Layer", ZoomToLayerClick));
			MenuItem ^mnuData = gcnew MenuItem("Data");
			mnuData->MenuItems->Add(gcnew MenuItem("Export Data", ExportDataClick));
			RenderableLegendItem::ContextMenuItems->Add(mnuData);
			RenderableLegendItem::ContextMenuItems->Add(gcnew MenuItem("Properties", ShowPropertiesClick));

			RenderableLegendItem::LegendSymbolMode = SymbolModes::Checkbox;
			LegendType = LegendTypes::Layer;
			RenderableLegendItem::IsExpanded = true;
			_propertyDialogProvider = gcnew PropertyDialogProvider();
			_propertyDialogProvider->ChangesApplied += _propertyDialogProvider_ChangesApplied;
		}

		void Layer::_propertyDialogProvider_ChangesApplied(Object ^sender, ChangedObjectEventArgs ^e)
		{
			CopyProperties(dynamic_cast<ILegendItem^>(e->Item));
		}

		bool Layer::CanReceiveItem(ILegendItem ^item)
		{
			if (item->GetParentItem() != this)
			{
				return false;
			}
			ILayer ^lyr = dynamic_cast<ILayer^>(item);
			if (lyr != nullptr)
			{
				return false;
			}
			IFrame ^mf = dynamic_cast<IFrame^>(item);
			if (mf != nullptr)
			{
				return false;
			}
			IGroup ^gr = dynamic_cast<IGroup^>(item);
			if (gr != nullptr)
			{
				return false;
			}
			return true;
		}

		bool Layer::IsWithinLegendSelection()
		{
			if (IsSelected)
			{
				return true;
			}
			ILayer ^lyr = dynamic_cast<ILayer^>(GetParentItem());
			while (lyr != nullptr)
			{
				if (lyr->IsSelected)
				{
					return true;
				}
				lyr = dynamic_cast<ILayer^>(lyr->GetParentItem());
			}
			return false;

		}

		void Layer::Invalidate(IEnvelope ^region)
		{
			if (_invalidatedRegion != nullptr)
			{
				// This is set to null when we do the redrawing, so we would rather expand
				// the redraw region than forget to update a modified area.
				_invalidatedRegion->ExpandToInclude(region);
			}
			else
			{
				_invalidatedRegion = region;
			}
		}

		void Layer::Invalidate()
		{
			OnItemChanged(this);
		}

		IDataSet ^Layer::DataSet::get()
		{
			return _dataSet;
		}

		void Layer::DataSet::set(IDataSet ^value)
		{
			_dataSet = value;
		}

		double Layer::DynamicVisibilityWidth::get()
		{
			return _dynamicVisibilityWidth;
		}

		void Layer::DynamicVisibilityWidth::set(double value)
		{
			_dynamicVisibilityWidth = value;
		}

		IEnvelope ^Layer::InvalidRegion::get()
		{
			return _invalidatedRegion;
		}

		void Layer::InvalidRegion::set(IEnvelope ^value)
		{
			_invalidatedRegion = value;
		}

		bool Layer::IsFinishedLoading::get()
		{
			return _isFinishedLoading;
		}

		void Layer::IsFinishedLoading::set(bool value)
		{
			_isFinishedLoading = value;
		}

		IFrame ^Layer::MapFrame::get()
		{
			return _mapFrame;
		}

		void Layer::MapFrame::set(IFrame ^value)
		{
			_mapFrame = value;
		}

		IProgressHandler ^Layer::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void Layer::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
			if (_progressMeter == nullptr)
			{
				_progressMeter = gcnew ProgressMeter(_progressHandler);
			}
			_progressMeter->ProgressHandler = value;
		}

		bool Layer::UseDynamicVisibility::get()
		{
			return _useDynamicVisibility;
		}

		void Layer::UseDynamicVisibility::set(bool value)
		{
			_useDynamicVisibility = value;
		}

		void Layer::OnZoomToLayer()
		{
			if (ZoomToLayer == nullptr)
			{
				return;
			}
			IEnvelope ^env = Envelope->Copy();
			ZoomToLayer(this, gcnew EnvelopeArgs(env));
		}

		void Layer::OnZoomToLayer(IEnvelope ^env)
		{
			ZoomToLayer(this, gcnew EnvelopeArgs(env));
		}

		void Layer::ExportDataClick(Object ^sender, EventArgs ^e)
		{
			OnExportData();
		}

		void Layer::ShowPropertiesClick(Object ^sender, EventArgs ^e)
		{
			// Allow subclasses to prevent this class from showing the default dialog
			HandledEventArgs ^result = gcnew HandledEventArgs(false);
			OnShowProperties(result);
			if (result->Handled)
			{
				return;
			}

			_editCopy = this->Copy();
			CopyProperties(_editCopy); // for some reason we are getting blank layers during edits, this tries to fix that
			_propertyDialogProvider->ShowDialog(_editCopy);


			LayerManager::DefaultLayerManager->ActiveProjectLayers = gcnew List<ILayer^>();


		}

		IPropertyDialogProvider ^Layer::PropertyDialogProvider::get()
		{
			return _propertyDialogProvider;
		}

		void Layer::PropertyDialogProvider::set(IPropertyDialogProvider ^value)
		{
			_propertyDialogProvider = value;
		}

		void Layer::OnShowProperties(HandledEventArgs ^e)
		{
			ShowProperties(this, e);
		}

		void Layer::OnCopyProperties(Object ^editCopy)
		{

			ILayer ^layer = dynamic_cast<ILayer^>(editCopy);
			if (layer != nullptr)
			{
				SuspendChangeEvent();
				RenderableLegendItem::OnCopyProperties(editCopy);
				ResumeChangeEvent();
			}

		}

		void Layer::ZoomToLayerClick(Object ^sender, EventArgs ^e)
		{
			OnZoomToLayer();
		}

		void Layer::RemoveLayerClick(Object ^sender, EventArgs ^e)
		{
			OnRemoveItem();
		}

		void Layer::OnLayerSelected()
		{
			if (LayerSelected == nullptr)
			{
				return;
			}
			IsSelected = true;
			LayerSelected(this, gcnew LayerEventArgs(this));
		}

		void Layer::OnFinishedLoading()
		{
			_isFinishedLoading = true;
			FinishedLoading(this, gcnew EventArgs());
		}

		void Layer::OnExportData()
		{

		}

		void Layer::OnCopy(Descriptor ^copy)
		{

			// Remove event handlers from the copy. (They will be set again when adding to a new map.)
			Layer ^copyLayer = dynamic_cast<Layer^>(copy);
			if (copyLayer == nullptr)
			{
				return;
			}
			if (copyLayer->LayerSelected != nullptr)
			{
				for each (auto handler in copyLayer->LayerSelected.GetInvocationList())
				{
					copyLayer->LayerSelected -= safe_cast<EventHandler<LayerEventArgs^>^>(handler);
				}
			}
			if (copyLayer->ZoomToLayer != nullptr)
			{
				for each (auto handler in copyLayer->ZoomToLayer.GetInvocationList())
				{
					copyLayer->ZoomToLayer -= safe_cast<EventHandler<EnvelopeArgs^>^>(handler);
				}
			}
			if (copyLayer->ShowProperties != nullptr)
			{
				for each (auto handler in copyLayer->ShowProperties.GetInvocationList())
				{
					copyLayer->ShowProperties -= safe_cast<HandledEventHandler^>(handler);
				}
			}
			if (copyLayer->FinishedLoading != nullptr)
			{
				for each (auto handler in copyLayer->FinishedLoading.GetInvocationList())
				{
					copyLayer->FinishedLoading -= safe_cast<EventHandler^>(handler);
				}
			}
			if (copyLayer->SelectionChanging != nullptr)
			{
				for each (auto handler in copyLayer->SelectionChanging.GetInvocationList())
				{
					copyLayer->SelectionChanging -= safe_cast<EventHandler<FeatureLayerSelectionEventArgs^>^>(handler);
				}
			}
			if (copyLayer->SelectionChanged != nullptr)
			{
				for each (auto handler in copyLayer->SelectionChanged.GetInvocationList())
				{
					copyLayer->SelectionChanged -= safe_cast<EventHandler^>(handler);
				}
			}
			RenderableLegendItem::OnCopy(copy);
		}

		ProgressMeter ^Layer::ProgressMeter::get()
		{
			return _progressMeter;
		}

		void Layer::ProgressMeter::set(ProgressMeter ^value)
		{
			_progressMeter = value;
		}

		ILayer ^Layer::OpenFile(String ^filename)
		{
			if (System::IO::File::Exists(filename) == false)
			{
				return nullptr;
			}
			return LayerManager::DefaultLayerManager::OpenLayer(filename);
		}

		ILayer ^Layer::OpenFile(String ^filename, IProgressHandler ^progressHandler)
		{
			return System::IO::File::Exists(filename) == false ? nullptr : LayerManager::DefaultLayerManager::OpenLayer(filename, progressHandler);
		}

		ILayer ^Layer::OpenFile(String ^filename, ICollection<ILayer^> ^container)
		{
			if (System::IO::File::Exists(filename) == false)
			{
				return nullptr;
			}
			ILayerManager ^dm = LayerManager::DefaultLayerManager;
			return dm->OpenLayer(filename, container);
		}

		ILayer ^Layer::OpenLayer(String ^filename, bool inRam, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler)
		{
			if (System::IO::File::Exists(filename) == false)
			{
				return nullptr;
			}
			ILayerManager ^dm = LayerManager::DefaultLayerManager;
			return dm->OpenLayer(filename, inRam, container, progressHandler);
		}

		bool Layer::ClearSelection([System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			affectedArea = nullptr;
			return false;
		}

		bool Layer::Select(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			affectedArea = nullptr;
			return false;
		}

		bool Layer::InvertSelection(IEnvelope ^region, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			affectedArea = nullptr;
			return false;
		}

		bool Layer::UnSelect(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			affectedArea = nullptr;
			return false;
		}

		bool Layer::SelectionEnabled::get()
		{
			return _selectionEnabled;
		}

		void Layer::SelectionEnabled::set(bool value)
		{
			_selectionEnabled = value;
		}

		void Layer::OnSelectionChanging(ISelection ^selection)
		{
			IFeatureLayer ^fl = dynamic_cast<IFeatureLayer^>(this);
			if (fl == nullptr)
			{
				return;
			}
			SelectionChanging(this, gcnew FeatureLayerSelectionEventArgs(fl, selection));
		}

		void Layer::OnSelectionChanged()
		{
			SelectionChanged(this, gcnew EventArgs());
		}
	}
}
