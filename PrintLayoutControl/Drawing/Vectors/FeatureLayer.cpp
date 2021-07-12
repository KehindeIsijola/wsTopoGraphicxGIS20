#include "FeatureLayer.h"
#include "../SnapShotEventArgs.h"
#include "../Labels/ILabelLayer.h"
#include "IFeatureScheme.h"
#include "ISelection.h"
#include "IDrawingFilter.h"
#include "IFeatureSymbolizer.h"
#include "IFeatureCategory.h"
#include "../ILayer.h"
#include "../ILegendItem.h"
#include "Selection.h"
#include "IDrawnState.h"
#include "../IProj.h"
#include "../ImageProjection.h"
#include "ExpressionEventArgs.h"
#include "IFilterCollection.h"
#include "DrawnState.h"
#include "../Descriptor.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureLayer::FeatureLayer(IFeatureSet ^featureSet)
		{
			Configure(featureSet);
		}

		FeatureLayer::FeatureLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container) : Layer(container)
		{
			Configure(featureSet);
		}

		FeatureLayer::FeatureLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler) : Layer(container, progressHandler)
		{
			Configure(featureSet);
		}

		void FeatureLayer::Configure(IFeatureSet ^featureSet)
		{
			_categoryExtents = gcnew Dictionary<IFeatureCategory^, IEnvelope^>();
			_drawingBounds = gcnew Rectangle(-32000, -32000, 64000, 64000);
			DataSet = featureSet;
			LegendText = featureSet->Name;
			_name = featureSet->Name;
			ContextMenuItems->Insert(2, gcnew MenuItem("View Attributes", ViewAttributesClick));
			ContextMenuItems->Insert(3, gcnew MenuItem("Set Dynamic Visibility", SetDynamicVisibility));
			MenuItem ^label = gcnew MenuItem("Labeling");
			label->MenuItems->Add(gcnew MenuItem("Label Setup", LabelSetupClick));
			label->MenuItems->Add(gcnew MenuItem("Set Dynamic Visibility", LabelExtentsClick));
			ContextMenuItems->Insert(4, label);
			MenuItem ^selection = gcnew MenuItem("Selection");
			ContextMenuItems->Insert(5, selection);
			selection->MenuItems->Add(gcnew MenuItem("Zoom to Selected Features", SelectionZoomClick));
			selection->MenuItems->Add(gcnew MenuItem("Create Layer from Selected Features", SelectionToLayerClick));


			// Categories and selections

			_drawingFilter = gcnew DrawingFilter(DataSet->Features, _scheme, 5000);

			// these are like a stored procedure that only care about the selection and no other drawing characteristics.
			_selectedFeatures = gcnew Selection(_drawingFilter);
			_selectedFeatures->Changed += SelectedFeaturesChanged;
			_unselectedFeatures = gcnew Selection(_drawingFilter);
			_labelDialog = gcnew LabelSetup();
			_labelDialog->ChangesApplied += LabelDialogChangesApplied;



		}

		void FeatureLayer::DataSetVerticesInvalidated(Object ^sender, EventArgs ^e)
		{
			Invalidate();
		}

		void FeatureLayer::SelectLayerClick(Object ^sender, EventArgs ^e)
		{
			OnLayerSelected();
		}

		void FeatureLayer::SetDynamicVisibility(Object ^sender, EventArgs ^e)
		{
			UseDynamicVisibility = true;
			DynamicVisibilityWidth = MapFrame->Extents->Width;
		}

		void FeatureLayer::LabelExtentsClick(Object ^sender, EventArgs ^e)
		{
			if (_labelLayer != nullptr)
			{
				_labelLayer->UseDynamicVisibility = true;
				_labelLayer->DynamicVisibilityWidth = MapFrame->Extents->Width;
			}
		}

		void FeatureLayer::SelectionZoomClick(Object ^sender, EventArgs ^e)
		{
			if (SelectedFeatures->Count == 0)
			{
				return;
			}
			OnZoomToLayer(SelectedFeatures->Envelope);
		}

		void FeatureLayer::SelectionToLayerClick(Object ^sender, EventArgs ^e)
		{
			IFeatureLayer ^newLayer;
			if (CreateLayerFromSelectedFeatures(newLayer))
			{
				IGroup ^grp = dynamic_cast<IGroup^>(GetParentItem());
				if (grp != nullptr)
				{
					int index = grp->Layers->IndexOf(this);
					grp->Layers->Insert(index + 1, newLayer);
				}
				newLayer->LegendText = LegendText + " selection";
			}
		}

		void FeatureLayer::SelectedFeaturesChanged(Object ^sender, EventArgs ^e)
		{
			OnSelectionChanging(_selectedFeatures);
			OnItemChanged();
			OnSelectionChanged();
		}

		void FeatureLayer::LabelDialogChangesApplied(Object ^sender, EventArgs ^e)
		{
			_labelLayer->CopyProperties(_labelDialog->Layer);
			_labelLayer->CreateLabels();
			if (MapFrame != nullptr)
			{
				MapFrame->Invalidate();
			}
		}

		void FeatureLayer::ApplyScheme(IFeatureScheme ^inScheme)
		{
			OnApplyScheme(inScheme);
		}

		bool FeatureLayer::ClearSelection([System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			affectedArea = _selectedFeatures->Envelope;
			bool changed = false;
			if (IsWithinLegendSelection() || _scheme->IsWithinLegendSelection())
			{
				if (_selectedFeatures->Count > 0)
				{
					changed = true;
				}
				_selectedFeatures->Clear();
			}
			else
			{
				SuspendChangeEvent();
				IDictionary<IFeature^, IDrawnState^> ^drawnStates = DrawingFilter->DrawnStates;
				for each (IFeatureCategory ^category in _scheme->GetCategories())
				{
					if (category->IsWithinLegendSelection())
					{
						IFeatureCategory ^cat = category;
						auto query = from KeyValuePair<IFeature^, IDrawnState^> pair in drawnStates where pair->Value->SchemeCategory == cat && pair->Value->IsSelected select pair::Key;
						List<IFeature^> ^selectedList = query->ToList();
						// Don't pass query directly in here, or it will be trying to modify the original list.
						if (selectedList->Count > 0)
						{
							changed = true;
						}
						_selectedFeatures->RemoveRange(selectedList);
					}
				}
				ResumeChangeEvent();
			}
			return changed;
		}

		void FeatureLayer::DrawSnapShot(Graphics ^g, IProj ^p)
		{

			throw gcnew NotImplementedException("This should be overridden in sub-classes");
		}

		void FeatureLayer::ExportSelection(String ^filename)
		{
			FeatureSet ^fs = _selectedFeatures->ToFeatureSet();
			fs->SaveAs(filename, true);
		}

		bool FeatureLayer::CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] IFeatureLayer ^%result)
		{
			// This needs to be overridden at the higher levels where drawing function
			// and point types exist, but is available here so that you don't need
			// to know what kind of feature layer you have to create an output layer.
			result = nullptr;
			return false;
		}

		bool FeatureLayer::InvertSelection(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes selectionMode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			affectedArea = _selectedFeatures->Envelope;
			IEnvelope ^region = tolerant;
			if (DataSet->FeatureType == FeatureTypes::Polygon)
			{
				region = strict;
			}
			List<IFeature^> ^regionFeatures = DataSet->Select(region);
			bool changed = false;
			if (IsWithinLegendSelection() || _scheme->IsWithinLegendSelection())
			{
				_selectedFeatures->SelectionMode = selectionMode;
				changed = _selectedFeatures->InvertSelection(region, affectedArea);
			}
			else
			{
				SuspendChangeEvent();
				IDictionary<IFeature^, IDrawnState^> ^drawnStates = DrawingFilter->DrawnStates;
				for each (IFeatureCategory ^category in _scheme->GetCategories())
				{
					if (!category->IsWithinLegendSelection())
					{
						continue;
					}
					IFeatureCategory ^cat = category;
					auto query = from KeyValuePair<IFeature^, IDrawnState^> pair in drawnStates where pair->Value->SchemeCategory == cat select pair::Key;
					List<IFeature^> ^selectedList = query->ToList();

					// The feature should be in both lists.
					IEnumerable<IFeature^> ^selectedRegionList = selectedList->Intersect(regionFeatures);

					if (selectedRegionList->Count() > 0)
					{
						changed = true;
					}
					for each (IFeature ^feature in selectedRegionList)
					{
						drawnStates[feature]->IsSelected = !drawnStates[feature]->IsSelected;
						affectedArea->ExpandToInclude(feature->Envelope);
					}
				}
				ResumeChangeEvent();
			}
			return changed;

		}

		void FeatureLayer::SelectAll()
		{
			if (IsWithinLegendSelection() || _scheme->IsWithinLegendSelection())
			{
				_selectedFeatures->AddRange(DataSet->Features);
			}
			else
			{
				SuspendChangeEvent();
				IDictionary<IFeature^, IDrawnState^> ^drawnStates = DrawingFilter->DrawnStates;
				for each (IFeatureCategory ^category in _scheme->GetCategories())
				{
					if (!category->IsWithinLegendSelection())
					{
						continue;
					}
					IFeatureCategory ^cat = category;
					auto query = from KeyValuePair<IFeature^, IDrawnState^> pair in drawnStates where pair->Value->SchemeCategory == cat && pair->Value->IsSelected == false select pair::Key;
					List<IFeature^> ^selectedList = query->ToList();
					_selectedFeatures->AddRange(selectedList);
				}
				ResumeChangeEvent();
			}
		}

		bool FeatureLayer::Select(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes selectionMode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			IEnvelope ^region = tolerant;
			if (DataSet->FeatureType == FeatureTypes::Polygon)
			{
				region = strict;
			}
			affectedArea = _selectedFeatures->Envelope;
			List<IFeature^> ^regionFeatures = DataSet->Select(region);
			bool changed = false;
			if (IsWithinLegendSelection() || _scheme->IsWithinLegendSelection())
			{
				_selectedFeatures->SelectionMode = selectionMode;
				changed = _selectedFeatures->AddRegion(region, affectedArea);
			}
			else
			{
				SuspendChangeEvent();
				IDictionary<IFeature^, IDrawnState^> ^drawnStates = DrawingFilter->DrawnStates;
				for each (IFeatureCategory ^category in _scheme->GetCategories())
				{
					if (!category->IsWithinLegendSelection())
					{
						continue;
					}
					IFeatureCategory ^cat = category;
					auto query = from KeyValuePair<IFeature^, IDrawnState^> pair in drawnStates where pair->Value->SchemeCategory == cat && pair->Value->IsSelected == false select pair::Key;
					List<IFeature^> ^selectedList = query->ToList();

					// The feature should be in both lists.
					IEnumerable<IFeature^> ^selectedRegionList = selectedList->Intersect(regionFeatures);

					if (selectedRegionList->Count() > 0)
					{
						changed = true;
					}
					_selectedFeatures->AddRange(selectedRegionList);
					for each (IFeature ^feature in selectedRegionList)
					{
						affectedArea->ExpandToInclude(feature->Envelope);
					}
				}
				ResumeChangeEvent();
			}
			return changed;

		}

		void FeatureLayer::Select(IEnumerable<int> ^featureIndices)
		{
			for each (int fid in featureIndices)
			{
				_selectedFeatures->Add(DataSet->Features[fid]);
			}

		}

		void FeatureLayer::Select(int featureIndex)
		{
			_selectedFeatures->Add(DataSet->Features[featureIndex]);
		}

		void FeatureLayer::Select(IFeature ^feature)
		{
			_selectedFeatures->Add(feature);

		}

		void FeatureLayer::SelectByAttribute(String ^filterExpression)
		{
			SelectByAttribute(filterExpression, ModifySelectionModes::Replace);
		}

		void FeatureLayer::SelectByAttribute(String ^filterExpression, ModifySelectionModes modifyMode)
		{
			List<IFeature^> ^newSelection = DataSet->SelectByAttribute(filterExpression);
			if (modifyMode == ModifySelectionModes::Replace)
			{
				_selectedFeatures->SuspendChanges();
				_selectedFeatures->Clear();
				_selectedFeatures->AddRange(newSelection);
				_selectedFeatures->ResumeChanges();
			}
			if (modifyMode == ModifySelectionModes::Append)
			{
				_selectedFeatures->SuspendChanges();
				_selectedFeatures->AddRange(newSelection);
				_selectedFeatures->ResumeChanges();
			}
			if (modifyMode == ModifySelectionModes::SelectFrom)
			{

				List<IFeature^> ^condition1 = _selectedFeatures->ToList();
				IEnumerable<IFeature^> ^result = condition1->Intersect(newSelection);
				_selectedFeatures->SuspendChanges();
				_selectedFeatures->Clear();
				_selectedFeatures->AddRange(result);
				_selectedFeatures->ResumeChanges();
			}
			if (modifyMode == ModifySelectionModes::Subtract)
			{
				_selectedFeatures->SuspendChanges();
				_selectedFeatures->RemoveRange(newSelection);
				_selectedFeatures->ResumeChanges();
			}
		}

		Bitmap ^FeatureLayer::SnapShot(IEnvelope ^geographicExtent, int width)
		{
			int height = Convert::ToInt32((geographicExtent->Height / geographicExtent->Width) * width);
			Bitmap ^bmp = gcnew Bitmap(width, height, System::Drawing::Imaging::PixelFormat::Format32bppArgb);
			Graphics ^g = Graphics::FromImage(bmp);
			ImageProjection ^p = gcnew ImageProjection(geographicExtent, gcnew Rectangle(0, 0, width, height));
			DrawSnapShot(g, p);
			delete g;
			OnSnapShotTaken(bmp);
			return bmp;

		}

		void FeatureLayer::ShowAttributes()
		{
			// Allow derived classes to prevent this
			HandledEventArgs ^result = gcnew HandledEventArgs(false);
			OnViewAttributes(result);
			if (result->Handled)
			{
				return;
			}

			AttributeDialog ^frm = gcnew AttributeDialog(this);
			if (DataSet->DataTable == nullptr)
			{
				DataSet->FillAttributes(); // load attributes the first time they are needed, not at the first load
			}
			frm->DisplayFilePathLable(DataSet->Filename);
			frm->FeatureSetData = DataSet;
			frm->DataSource = DataSet->DataTable;
			frm->Show();
			frm->SelectionChanged += FrmSelectionChanged;
			frm->SelectioinZoom += FrmSelectioinZoom;
			frm->RefreshMap += FrmRefreshMap;
			frm->ZoomToShapeBeingEdited += frm_ZoomToShapeBeingEdited;
		}

		void FeatureLayer::frm_ZoomToShapeBeingEdited(Object ^sender, EventArgs ^e)
		{
			//this will zoom to Edited features
			AttributeDialog ^frm = dynamic_cast<AttributeDialog^>(sender);
			int index = frm->CurrentIndexRow;
			this->ParentMapFrame()->Extents = DataSet->Features[index].Envelope;
			OnItemChanged();
		}

		void FeatureLayer::FrmRefreshMap(Object ^sender, EventArgs ^e)
		{
			this->ClearSelection();
			OnItemChanged();
		}

		void FeatureLayer::FrmSelectioinZoom(Object ^sender, EventArgs ^e)
		{
			//this will zoom to selected features
			this->ParentMapFrame()->Extents = SelectedFeatures->Envelope;
			OnItemChanged();
		}

		void FeatureLayer::FrmSelectionChanged(Object ^sender, EventArgs ^e)
		{
			AttributeDialog ^frm = dynamic_cast<AttributeDialog^>(sender);
			List<IFeature^> ^features = gcnew List<IFeature^>();
			if (frm != nullptr)
			{
				for each (DataGridViewRow ^row in frm->Selection)
				{
					features->Add(DataSet->Features[row->Index]);
				}
				frm->DisplaySelectedRowNumberLable(frm->Selection->Count);
			}

			SelectedFeatures->Clear();
			SelectedFeatures->AddRange(features);
			OnItemChanged();
		}

		void FeatureLayer::UnSelectAll()
		{
			SelectedFeatures->Clear();
		}

		void FeatureLayer::UnSelect(IEnumerable<int> ^featureIndices)
		{
			for each (int fid in featureIndices)
			{
				_selectedFeatures->Remove(DataSet->Features[fid]);
			}

		}

		void FeatureLayer::UnSelect(int featureIndex)
		{
			_selectedFeatures->Remove(DataSet->Features[featureIndex]);
		}

		void FeatureLayer::UnSelect(IFeature ^feature)
		{
			_selectedFeatures->Remove(feature);
		}

		bool FeatureLayer::UnSelect(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes selectionMode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			_selectedFeatures->SelectionMode = selectionMode;
			IEnvelope ^region = tolerant;
			if (DataSet->FeatureType == FeatureTypes::Polygon)
			{
				region = strict;
			}
			return _selectedFeatures->RemoveRegion(region, affectedArea);
		}

		void FeatureLayer::OnShowProperties(HandledEventArgs ^e)
		{
			FeatureLayerDialog ^ldg = gcnew FeatureLayerDialog(this);
			ldg->ShowDialog();
			e->Handled = true;
		}

		int FeatureLayer::ChunkSize::get()
		{
			return _drawingFilter->ChunkSize;
		}

		void FeatureLayer::ChunkSize::set(int value)
		{
			_drawingFilter->ChunkSize = value;
		}

		IFeatureSet ^FeatureLayer::DataSet::get()
		{
			return dynamic_cast<IFeatureSet^>(Layer::DataSet);
		}

		void FeatureLayer::DataSet::set(IFeatureSet ^value)
		{
			if (DataSet != nullptr)
			{
				OnIgnoreFeaturesetEvents(DataSet);
			}
			Layer::DataSet = value;
			OnHandleFeaturesetEvents(DataSet);
		}

		Rectangle ^FeatureLayer::DrawingBounds::get()
		{
			return _drawingBounds;
		}

		void FeatureLayer::DrawingBounds::set(Rectangle ^value)
		{
			_drawingBounds = value;
		}

		IDrawingFilter ^FeatureLayer::DrawingFilter::get()
		{
			return _drawingFilter;
		}

		void FeatureLayer::DrawingFilter::set(IDrawingFilter ^value)
		{
			_drawingFilter = value;
		}

		IEnvelope ^FeatureLayer::Envelope::get()
		{
			if (DataSet == nullptr)
			{
				return gcnew Envelope();
			}
			return DataSet->Envelope;
		}

		ILabelLayer ^FeatureLayer::LabelLayer::get()
		{
			return _labelLayer;
		}

		void FeatureLayer::LabelLayer::set(ILabelLayer ^value)
		{
			_labelLayer = value;
			_labelLayer->FeatureLayer = this;
			_labelLayer->CreateLabels();
			OnItemChanged();
		}

		IEnumerable<ILegendItem^> ^FeatureLayer::LegendItems::get()
		{
			if (Symbology->AppearsInLegend)
			{
				List<ILegendItem^> ^list = gcnew List<ILegendItem^>();
				list->Add(Symbology);
				return list;
			}
			return Symbology->GetCategories()->Cast<ILegendItem^>();
		}

		String ^FeatureLayer::Name::get()
		{
			return _name;
		}

		void FeatureLayer::Name::set(String ^value)
		{
			_name = value;
		}

		IFeatureScheme ^FeatureLayer::Symbology::get()
		{
			return _scheme;
		}

		void FeatureLayer::Symbology::set(IFeatureScheme ^value)
		{
			if (value == _scheme)
			{
				return;
			}
			OnExcludeScheme(_scheme);
			_scheme = value;
			OnIncludeScheme(value);
			ApplyScheme(value);
		}

		void FeatureLayer::OnExcludeScheme(IFeatureScheme ^scheme)
		{
			if (_scheme == nullptr)
			{
				return;
			}
			_scheme->ItemChanged -= SchemeItemChanged;
			_scheme->SetParentItem(nullptr);
			_scheme->SelectFeatures -= OnSelectFeatures;
		}

		void FeatureLayer::OnIncludeScheme(IFeatureScheme ^scheme)
		{
			if (scheme == nullptr)
			{
				return;
			}
			_scheme->ItemChanged += SchemeItemChanged;
			_scheme->SetParentItem(this);
			_scheme->SelectFeatures += OnSelectFeatures;
		}

		void FeatureLayer::OnSelectFeatures(Object ^sender, ExpressionEventArgs ^e)
		{
			SelectByAttribute(e->Expression);
		}

		void FeatureLayer::SchemeItemChanged(Object ^sender, EventArgs ^e)
		{
			OnItemChanged(sender);
		}

		IFilterCollection ^FeatureLayer::SelectedFeatures::get()
		{
			return _selectedFeatures;
		}

		bool FeatureLayer::ShowLabels::get()
		{
			return _showLabels;
		}

		void FeatureLayer::ShowLabels::set(bool value)
		{
			_showLabels = value;
			OnItemChanged();
		}

		IFeatureSymbolizer ^FeatureLayer::Symbolizer::get()
		{
			if (_scheme != nullptr)
			{
				IEnumerable<IFeatureCategory^> ^categories = _scheme->GetCategories();
				if (categories != nullptr)
				{
					if (categories->Count() > 0)
					{
						return categories->First().Symbolizer;
					}
				}
			}
			return _featureSymbolizer;

		}

		void FeatureLayer::Symbolizer::set(IFeatureSymbolizer ^value)
		{
			value->SetParentItem(this);
			bool defaultExisted = false;
			if (_scheme != nullptr)
			{
				IEnumerable<IFeatureCategory^> ^categories = _scheme->GetCategories();
				if (categories != nullptr)
				{
					if (categories->Count() > 0)
					{

						categories->First()->Symbolizer = value;
						defaultExisted = true;
					}
				}
			}
			if (defaultExisted == false)
			{
				_featureSymbolizer = value;
			}


		}

		IFeatureSymbolizer ^FeatureLayer::SelectionSymbolizer::get()
		{
			if (_scheme != nullptr)
			{
				IEnumerable<IFeatureCategory^> ^categories = _scheme->GetCategories();
				if (categories != nullptr)
				{
					if (categories->Count() > 0)
					{
						return categories->First().SelectionSymbolizer;
					}
				}
			}
			return _selectionFeatureSymbolizer;
		}

		void FeatureLayer::SelectionSymbolizer::set(IFeatureSymbolizer ^value)
		{
			value->SetParentItem(this);
			bool defaultExisted = false;
			if (_scheme != nullptr)
			{
				IEnumerable<IFeatureCategory^> ^categories = _scheme->GetCategories();
				if (categories != nullptr)
				{
					if (categories->Count() > 0)
					{

						categories->First()->SelectionSymbolizer = value;
						defaultExisted = true;
					}
				}
			}
			if (defaultExisted == false)
			{
				_selectionFeatureSymbolizer = value;
			}

		}

		void FeatureLayer::OnHandleFeaturesetEvents(IFeatureSet ^featureSet)
		{
			if (featureSet == nullptr)
			{
				return;
			}
			DataSet->VerticesInvalidated += DataSetVerticesInvalidated;
			DataSet->FeatureAdded += DataSetFeatureAdded;
			DataSet->FeatureRemoved += DataSetFeatureRemoved;
		}

		void FeatureLayer::DataSetFeatureRemoved(Object ^sender, FeatureEventArgs ^e)
		{
			_drawingFilter->DrawnStates->Remove(e->Feature);
		}

		void FeatureLayer::DataSetFeatureAdded(Object ^sender, FeatureEventArgs ^e)
		{
			if (_drawingFilter == nullptr)
			{
				return;
			}
			if (_drawingFilter->DrawnStates == nullptr)
			{
				return;
			}
			_drawingFilter->DrawnStates->Add(e->Feature, gcnew DrawnState(Symbology->GetCategories()->First(), false, 0, true));
		}

		void FeatureLayer::OnIgnoreFeaturesetEvents(IFeatureSet ^featureSet)
		{
			if (featureSet == nullptr)
			{
				return;
			}
			DataSet->VerticesInvalidated -= DataSetVerticesInvalidated;
			DataSet->FeatureAdded -= DataSetFeatureAdded;
			DataSet->FeatureRemoved -= DataSetFeatureRemoved;

		}

		IFilterCollection ^FeatureLayer::UnSelectedFeatures::get()
		{
			return _unselectedFeatures;
		}

		IDictionary<IFeatureCategory^, IEnvelope^> ^FeatureLayer::CategoryExtents::get()
		{
			return _categoryExtents;
		}

		IEnvelope ^FeatureLayer::CalculateCategoryExtent(IFeatureCategory ^category)
		{
			IDictionary<IFeature^, IDrawnState^> ^features = _drawingFilter->DrawnStates;
			IEnvelope ^env = gcnew Envelope();
			for each (IFeature ^f in DataSet->Features)
			{
				if (category == features[f]->SchemeCategory)
				{
					env->ExpandToInclude(f->Envelope);
				}
			}
			if (_categoryExtents->Keys->Contains(category))
			{
				_categoryExtents[category] = env;
			}
			else
			{
				_categoryExtents->Add(category, env);
			}
			return env;
		}

		void FeatureLayer::OnApplyScheme(IFeatureScheme ^scheme)
		{
			_drawingFilter->ApplyScheme(scheme);
			_categoryExtents->Clear();
			OnSchemeApplied();
			OnItemChanged(this);
		}

		void FeatureLayer::OnSchemeApplied()
		{
			SchemeApplied(this, gcnew EventArgs());
		}

		void FeatureLayer::OnCopy(Descriptor ^copy)
		{
			// Remove event handlers from the copy (since Memberwise clone also clones handlers.)
			FeatureLayer ^flCopy = dynamic_cast<FeatureLayer^>(copy);
			if (flCopy == nullptr)
			{
				return;
			}
			if (flCopy->ViewAttributes != nullptr)
			{
				for each (auto handler in flCopy->ViewAttributes.GetInvocationList())
				{
					flCopy->ViewAttributes -= safe_cast<HandledEventHandler^>(handler);
				}
			}
			if (flCopy->LabelSetup != nullptr)
			{
				for each (auto handler in flCopy->LabelSetup.GetInvocationList())
				{
					flCopy->LabelSetup -= safe_cast<HandledEventHandler^>(handler);
				}
			}
			if (flCopy->SnapShotTaken != nullptr)
			{
				for each (auto handler in flCopy->SnapShotTaken.GetInvocationList())
				{
					flCopy->SnapShotTaken -= safe_cast<EventHandler<SnapShotEventArgs^>^>(handler);
				}
			}
			if (flCopy->SchemeApplied != nullptr)
			{
				for each (auto handler in flCopy->SchemeApplied.GetInvocationList())
				{
					flCopy->SchemeApplied -= safe_cast<EventHandler^>(handler);
				}
			}


			Layer::OnCopy(copy);
		}

		void FeatureLayer::OnCreateLabels()
		{
			_labelLayer = gcnew LabelLayer();
		}

		void FeatureLayer::OnExportData()
		{
			ExportFeature ^frmExport = gcnew ExportFeature();
			frmExport->Filename = DataSet->Filename;
			if (frmExport->ShowDialog() != DialogResult::OK)
			{
				return;
			}
			if (frmExport->FeaturesIndex == 0)
			{
				DataSet->SaveAs(frmExport->Filename, true);
			}
			else if (frmExport->FeaturesIndex == 1)
			{
				FeatureSet ^fs = SelectedFeatures->ToFeatureSet();
				fs->SaveAs(frmExport->Filename, true);
			}
			else if (frmExport->FeaturesIndex == 2)
			{
				List<IFeature^> ^features = DataSet->Select(MapFrame->Extents);
				FeatureSet ^fs = gcnew FeatureSet(features);
				if (fs->Features->Count == 0)
				{
					fs->CopyTableSchema(DataSet);
				}
				fs->SaveAs(frmExport->Filename, true);
			}
			AddToMapDialog ^dlgAddLayer = gcnew AddToMapDialog();
			if (dlgAddLayer->ShowDialog() != DialogResult::OK)
			{
				return;
			}
			if (dlgAddLayer->AddLayer == false)
			{
				return;
			}
			IFeatureLayer ^newLayer = dynamic_cast<IFeatureLayer^>(OpenFile(frmExport->Filename));
			IGroup ^parent = dynamic_cast<IGroup^>(GetParentItem());
			if (parent != nullptr)
			{
				int index = parent->Layers->IndexOf(this);
				if (newLayer != nullptr)
				{
					parent->Layers->Insert(index + 1, newLayer);
				}
			}
		}

		void FeatureLayer::OnLabelSetup(HandledEventArgs ^e)
		{
			LabelSetup(this, e);
		}

		void FeatureLayer::OnSnapShotTaken(Bitmap ^e)
		{
			SnapShotTaken(this, gcnew SnapShotEventArgs(e));
		}

		void FeatureLayer::OnViewAttributes(HandledEventArgs ^e)
		{
			ViewAttributes(this, e);
		}

		void FeatureLayer::LabelSetupClick(Object ^sender, EventArgs ^e)
		{
			HandledEventArgs ^result = gcnew HandledEventArgs(false);
			OnLabelSetup(result);
			if (result->Handled)
			{
				return;
			}

			if (_labelLayer == nullptr)
			{
				OnCreateLabels();
				ShowLabels = true;
			}
			_labelDialog->Layer = _labelLayer->Copy();
			_labelDialog->Show();

		}

		void FeatureLayer::ViewAttributesClick(Object ^sender, EventArgs ^e)
		{
			ShowAttributes();

		}
	}
}
