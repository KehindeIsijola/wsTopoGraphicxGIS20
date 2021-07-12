#include "FeatureScheme.h"
#include "ExpressionEventArgs.h"
#include "../Descriptor.h"
#include "FeatureEditorSettings.h"
#include "IFeatureCategory.h"
#include "../ILegendItem.h"
#include "IFeatureLayer.h"
#include "../ILayer.h"
#include "Statistics.h"
#include "ClassificationTypes.h"
#include "../ICategory.h"
#include "../Size2D.h"
#include "Points/IPointSymbolizer.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureScheme::FeatureScheme()
		{
			// This normally is replaced by a shape type specific collection, and is just a precaution.
			_appearsInLegend = false;
			EditorSettings = gcnew FeatureEditorSettings();
			Breaks = gcnew List<Break^>();

		}

		bool FeatureScheme::AppearsInLegend::get()
		{
			return _appearsInLegend;
		}

		void FeatureScheme::AppearsInLegend::set(bool value)
		{
			_appearsInLegend = value;
		}

		FeatureEditorSettings ^FeatureScheme::EditorSettings::get()
		{
			return dynamic_cast<FeatureEditorSettings^>(Scheme::EditorSettings);
		}

		void FeatureScheme::EditorSettings::set(FeatureEditorSettings ^value)
		{
			Scheme::EditorSettings = value;
		}

		UITypeEditor ^FeatureScheme::PropertyEditor::get()
		{
			return _propertyEditor;
		}

		void FeatureScheme::PropertyEditor::set(UITypeEditor ^value)
		{
			_propertyEditor = value;
		}

		void FeatureScheme::OnCopy(Descriptor ^copy)
		{
			FeatureScheme ^scheme = dynamic_cast<FeatureScheme^>(copy);
			if (scheme != nullptr && scheme->SelectFeatures != nullptr)
			{
				for each (auto handler in scheme->SelectFeatures.GetInvocationList())
				{
					scheme->SelectFeatures -= safe_cast<EventHandler<ExpressionEventArgs^>^>(handler);
				}
			}


			// Disconnecting the parent prevents the immediate application of copied scheme categories to the original layer.
			SuspendEvents();
			Scheme::OnCopy(copy);
			ResumeEvents();
		}

		void FeatureScheme::OnCopyProperties(Object ^source)
		{
			Scheme::OnCopyProperties(source);
			ILegendItem ^parent = GetParentItem();
			IFeatureLayer ^p = dynamic_cast<IFeatureLayer^>(parent);
			if (p != nullptr)
			{
				p->ApplyScheme(this);
			}
		}

		IEnumerable<ILegendItem^> ^FeatureScheme::LegendItems::get()
		{
			if (AppearsInLegend)
			{
				return GetCategories()->Cast<ILegendItem^>();
			}

			return Scheme::LegendItems;
		}

		bool FeatureScheme::IsWithinLegendSelection()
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

		void FeatureScheme::OnSetParentItem(ILegendItem ^value)
		{
			Scheme::OnSetParentItem(value);
			if (_appearsInLegend)
			{
				return;
			}
			IEnumerable<IFeatureCategory^> ^categories = GetCategories();
			for each (IFeatureCategory ^category in categories)
			{
				category->SetParentItem(value);
			}
		}

		void FeatureScheme::GetValues(DataTable ^table)
		{
			Values = gcnew List<double>();
			String ^normField = EditorSettings->NormField;
			String ^fieldName = EditorSettings->FieldName;
			if (!String::IsNullOrEmpty(EditorSettings->ExcludeExpression))
			{
				array<DataRow^> ^rows = table->Select("NOT (" + EditorSettings->ExcludeExpression + ")");
				for each (DataRow ^row in rows)
				{
					if (rows->Length < EditorSettings->MaxSampleCount)
					{
						double val;
						if (!double::TryParse(row[fieldName].ToString(), val))
						{
							continue;
						}
						if (double::IsNaN(val))
						{
							continue;
						}

						if (normField != nullptr)
						{
							double norm;
							if (!double::TryParse(row[normField].ToString(), norm) || double::IsNaN(val))
							{
								continue;
							}
							Values->Add(val / norm);
							continue;
						}
						Values->Add(val);
					}
					else
					{
						Dictionary<int, double> ^randomValues = gcnew Dictionary<int, double>();
						int count = EditorSettings->MaxSampleCount;
						int max = rows->Length;
						Random ^rnd = gcnew Random();
						for (int i = 0; i < count; i++)
						{
							double val;
							double norm = 1;
							int index;
							bool failed = false;
							do
							{
								index = rnd->Next(max);
								if (!double::TryParse(rows[index][fieldName]->ToString(), val))
								{
									failed = true;
								}
								if (normField == nullptr)
								{
									continue;
								}
								if (!double::TryParse(rows[index][normField]->ToString(), norm))
								{
									failed = true;
								}
							} while (randomValues.ContainsKey(index) || double.IsNaN(val) || failed);
							if (normField != nullptr)
							{
								Values->Add(val / norm);
							}
							else
							{
								Values->Add(val);
							}

							randomValues->Add(index, val);
						}
					}

				}
				Values->Sort();
				Statistics->Calculate(Values);
				return;

			}


			if (table->Rows->Count < EditorSettings->MaxSampleCount)
			{
				// Simply grab all the values
				for each (DataRow ^row in table->Rows)
				{
					double val;
					if (!double::TryParse(row[fieldName].ToString(), val))
					{
						continue;
					}
					if (double::IsNaN(val))
					{
						continue;
					}
					if (normField == nullptr)
					{
						Values->Add(val);
						continue;
					}
					double norm;
					if (!double::TryParse(row[normField].ToString(), norm) || double::IsNaN(val))
					{
						continue;
					}
					Values->Add(val / norm);
					continue;
				}
			}
			else
			{
				// Grab random samples
				Dictionary<int, double> ^randomValues = gcnew Dictionary<int, double>();
				int count = EditorSettings->MaxSampleCount;
				int max = table->Rows->Count;
				Random ^rnd = gcnew Random();
				for (int i = 0; i < count; i++)
				{
					double val;
					double norm = 1;
					int index;
					bool failed = false;
					do
					{
						index = rnd->Next(max);
						if (!double::TryParse(table->Rows[index][fieldName].ToString(), val))
						{
							failed = true;
						}
						if (normField == nullptr)
						{
							continue;
						}
						if (!double::TryParse(table->Rows[index][normField].ToString(), norm))
						{
							failed = true;
						}
					} while (randomValues.ContainsKey(index) || double.IsNaN(val) || failed);
					if (normField != nullptr)
					{
						Values->Add(val / norm);
					}
					else
					{
						Values->Add(val);
					}

					randomValues->Add(index, val);
				}
			}
			Values->Sort();
		}

		List<Break^> ^FeatureScheme::GetUniqueValues(String ^fieldName, DataTable ^table)
		{
			ArrayList ^lst = gcnew ArrayList();

			for each (DataRow ^dr in table->Rows)
			{
				Object ^val = (dr[fieldName] != nullptr) ? dr[fieldName] : "[NULL]";
				if (val->ToString() == "")
				{
					val = "[NULL]";
				}
				if (lst->Contains(val))
				{
					continue;
				}
				lst->Add(val);
			}
			lst->Sort();
			List<Break^> ^result = gcnew List<Break^>();
			for each (Object ^item in lst)
			{
				result->Add(gcnew Break(item->ToString()));
			}
			return result;
		}

		void FeatureScheme::RegenerateColors()
		{
			List<IFeatureCategory^> ^cats = GetCategories()->ToList();
			List<Color^> ^colors = GetColorSet(cats->Count);
			int i = 0;
			for each (IFeatureCategory ^category in cats)
			{
				category->SetColor(colors[i]);
				i++;
			}
		}

		void FeatureScheme::CreateCategories(DataTable ^table)
		{
			String ^fieldName = EditorSettings->FieldName;
			if (EditorSettings->ClassificationType == ClassificationTypes::Custom)
			{
				return;
			}
			if (EditorSettings->ClassificationType == ClassificationTypes::UniqueValues)
			{
				CreateUniqueCategories(fieldName, table);
			}
			else
			{
				if (table->Columns[fieldName]->DataType == String::typeid)
				{
					MessageBox::Show(MessageStrings::FieldNotNumeric);
					return;
				}
				if (GetUniqueValues(fieldName, table)->Count <= EditorSettings->NumBreaks)
				{
					CreateUniqueCategories(fieldName, table);
				}
				else
				{
					GetValues(table);
					CreateBreakCategories();
				}

			}

			AppearsInLegend = true;
			LegendText = fieldName;
		}

		bool FeatureScheme::CheckFieldType(String ^fieldName, DataTable ^table)
		{
			return table->Columns[fieldName]->DataType == String::typeid;
		}

		void FeatureScheme::CreateUniqueCategories(String ^fieldName, DataTable ^table)
		{
			Breaks = GetUniqueValues(fieldName, table);
			List<double> ^sizeRamp = GetSizeSet(Breaks->Count);
			List<Color^> ^colorRamp = GetColorSet(Breaks->Count);
			String ^fieldExpression = "[" + fieldName->ToUpper() + "]";
			ClearCategories();

			bool isStringField = CheckFieldType(fieldName, table);

			int colorIndex = 0;

			for each (Break ^brk in Breaks)
			{
				//get the color for the category
				Color ^randomColor = colorRamp[colorIndex];
				double size = sizeRamp[colorIndex];
				IFeatureCategory ^cat = dynamic_cast<IFeatureCategory^>(CreateNewCategory(randomColor, size));

				if (cat != nullptr)
				{
					//cat.SelectionSymbolizer = _selectionSymbolizer.Copy();
					cat->LegendText = brk->Name;
					if (isStringField)
					{
						cat->FilterExpression = fieldExpression + "= '" + brk->Name->Replace("'", "''") + "'";
					}
					else
					{
						cat->FilterExpression = fieldExpression + "=" + brk->Name;
					}

					AddCategory(cat);

				}

				colorIndex++;
			}
		}

		IFeatureCategory ^FeatureScheme::CreateRandomCategory(String ^filterExpression)
		{
			return nullptr;
		}

		ICategory ^FeatureScheme::CreateRandomCategory()
		{
			return CreateRandomCategory("");
		}

		void FeatureScheme::OnSelectFeatures(Object ^sender, ExpressionEventArgs ^e)
		{
			ExpressionEventArgs ^myE = e;
			if (EditorSettings->ExcludeExpression != nullptr)
			{
				myE = gcnew ExpressionEventArgs(myE->Expression + " AND NOT (" + EditorSettings->ExcludeExpression + ")");
			}
			SelectFeatures(sender, myE);
		}

		Color ^FeatureScheme::CreateRandomColor()
		{
			Random ^rnd = gcnew Random(DateTime::Now.Millisecond);
			return CreateRandomColor(rnd);
		}

		List<double> ^FeatureScheme::GetSizeSet(int count)
		{
			List<double> ^result = gcnew List<double>();
			if (EditorSettings->UseSizeRange)
			{
				double start = EditorSettings->StartSize;
				double dr = (EditorSettings->EndSize - start);
				double dx = dr / count;
				if (!EditorSettings->RampColors)
				{
					Random ^rnd = gcnew Random(DateTime::Now.Millisecond);
					for (int i = 0; i < count; i++)
					{
						result->Add(start + rnd->NextDouble() * dr);
					}
				}
				else
				{
					for (int i = 0; i < count; i++)
					{
						result->Add(start + i * dx);
					}
				}
			}
			else
			{
				Size2D ^sizes = gcnew Size2D(2, 2);
				IPointSymbolizer ^ps = dynamic_cast<IPointSymbolizer^>(EditorSettings->TemplateSymbolizer);
				if (ps != nullptr)
				{
					sizes = ps->GetSize();
				}
				double size = Math::Max(sizes->Width, sizes->Height);
				for (int i = 0; i < count; i++)
				{
					result->Add(size);
				}
			}
			return result;
		}
	}
}
