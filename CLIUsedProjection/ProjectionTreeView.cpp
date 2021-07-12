#include "ProjectionTreeView.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			using namespace System;
			using namespace System::Collections::Generic;
			using namespace System::Linq;
			using namespace System::Text;
			using namespace System::Windows::Forms;
			using namespace System::Data;
			using namespace System::Data::OleDb;
			using namespace System::Collections;
			using namespace System::Drawing;
			using namespace System::IO;
			using namespace System::ComponentModel;

			BoundingBox::BoundingBox(double minX, double maxX, double minY, double maxY)
			{
				xMin = minX;
				yMin = minY;
				xMax = maxX;
				yMax = maxY;
			}

			ProjectionTreeView::ProjectionTreeView()
			{
				this->ImageList = this->CreateImageList();

				CreateContextMenu();

				m_dctLocalWithClassification = gcnew Hashtable();
				array<int> ^codes = {4617, 4214, 4490, 4555, 4610, 4612, 4301, 4755, 4283, 4200};
				for each (int code in codes)
				{
					m_dctLocalWithClassification->Add(code, nullptr);
				}

				m_dctUsaStates = gcnew Hashtable();
				array<int> ^codes2 = {4267, 4269, 4152, 4759};
				for each (int code in codes2)
				{
					m_dctUsaStates->Add(code, nullptr);
				}

				this->SetEventHandlers();
			}

			void ProjectionTreeView::SetEventHandlers()
			{
				this->BeforeCollapse += gcnew TreeViewCancelEventHandler(this, &ProjectionTreeView::ProjectionTreeView_BeforeCollapse);
				this->BeforeExpand += gcnew TreeViewCancelEventHandler(this, &ProjectionTreeView::ProjectionTreeView_BeforeExpand);
				this->AfterSelect += gcnew TreeViewEventHandler(this, &ProjectionTreeView::ProjectionTreeView_AfterSelect);
				this->NodeMouseDoubleClick += gcnew System::Windows::Forms::TreeNodeMouseClickEventHandler(this, &ProjectionTreeView::ProjectionTreeView_NodeMouseDoubleClick);
				this->NodeMouseClick += gcnew TreeNodeMouseClickEventHandler(this, &ProjectionTreeView::ProjectionTreeView_NodeMouseClick);
			}

			ImageList ^ProjectionTreeView::CreateImageList()
			{
				ImageList ^list = gcnew ImageList();
				list->ColorDepth = ColorDepth::Depth24Bit;

				Bitmap ^bmp = gcnew Bitmap(MapWindow::Controls->Properties->Resources->folder, Size(16, 16));
				list->Images->Add(bmp);

				bmp = gcnew Bitmap(MapWindow::Controls->Properties->Resources->folder_open, Size(16, 16));
				list->Images->Add(bmp);

				bmp = gcnew Bitmap(MapWindow::Controls->Properties->Resources->globe, Size(16, 16));
				list->Images->Add(bmp);

				bmp = gcnew Bitmap(MapWindow::Controls->Properties->Resources->map, Size(16, 16));
				list->Images->Add(bmp);

				bmp = gcnew Bitmap(MapWindow::Controls->Properties->Resources->map_add, Size(16, 16));
				list->Images->Add(bmp);

				bmp = gcnew Bitmap(MapWindow::Controls->Properties->Resources->map_delete, Size(16, 16));
				list->Images->Add(bmp);

				return list;
			}

			bool ProjectionTreeView::InitializeByExePath(String ^executablePath, MapWindow::Interfaces::IMapWin ^mapWin)
			{
				String ^path = System::IO::Path::GetDirectoryName(executablePath) + R"(\Projections\)";
				if (!Directory::Exists(path))
				{
					MessageBox::Show("Projections folder isn't found: " + path);
					return false;
				}

				array<String^> ^files = Directory::GetFiles(path, "*.mdb");
				if (files->Length != 1)
				{
					MessageBox::Show("A single database is expected. " + files->Length.ToString() + " databases are found." + Environment::NewLine + "Path : " + path + Environment::NewLine);
					return false;
				}
				else
				{
					this->Initialize(files[0], mapWin);
					return true;
				}
			}

			bool ProjectionTreeView::Initialize(String ^databaseName, MapWindow::Interfaces::IMapWin ^mapWin)
			{
				m_mapWin = mapWin; // null is acceptable as well
				try
				{
					m_database = gcnew ProjectionDatabase(databaseName, gcnew MapWindow::Data->SQLiteProvider());
				}
				catch (Exception ^ex)
				{
					MessageBox::Show(ex->Message);
					return false;
				}
				return true;
			}

			bool ProjectionTreeView::Initialize(ProjectionDatabase ^database, MapWindow::Interfaces::IMapWin ^mapWin)
			{
				m_mapWin = mapWin; // null is acceptable as well

				if (database->Name == "")
				{
					return false;
				}

				this->m_database = database;
				return true;
			}

			void ProjectionTreeView::CreateContextMenu()
			{
				m_contextMenu = gcnew ContextMenuStrip();
				m_contextMenu->ImageList = this->ImageList;
				m_contextMenu->Items->Add(CONTEXT_ADD_TO_FAVORITE)->ImageIndex = ICON_PLUS;
				m_contextMenu->Items->Add(CONTEXT_REMOVE_FROM_FAVORITE)->ImageIndex = ICON_MINUS;
				m_contextMenu->Items->Add(gcnew ToolStripSeparator());
				m_contextMenu->Items->Add(CONTEXT_SHOW_PROPERTIES);
				for each (ToolStripItem ^item in m_contextMenu->Items)
				{
					item->Name = item->Text;
				}

				m_contextMenu->ItemClicked += gcnew System::Windows::Forms::ToolStripItemClickedEventHandler(this, &ProjectionTreeView::m_contextMenu_ItemClicked);
			}

			void ProjectionTreeView::ProjectionTreeView_NodeMouseClick(Object ^sender, TreeNodeMouseClickEventArgs ^e)
			{
				if (e->Button == MouseButtons::Right)
				{
					if (e->Node != nullptr)
					{
						this->SelectedNode = e->Node;
					}

					if (e->Node->ImageIndex == ICON_GLOBE || e->Node->ImageIndex == ICON_MAP)
					{
						TreeNode ^nodeFavorite = this->Nodes[NODE_FAVORITE];
						TreeNode ^nodeProjected = nodeFavorite->Nodes[NODE_PROJECTED];
						TreeNode ^nodeGeograpical = nodeFavorite->Nodes[NODE_GEOGRAPHICAL];

						bool favorite = e->Node->Parent == nodeProjected || e->Node->Parent == nodeGeograpical;
						m_contextMenu->Items[CONTEXT_ADD_TO_FAVORITE]->Visible = !favorite;
						m_contextMenu->Items[CONTEXT_REMOVE_FROM_FAVORITE]->Visible = favorite;

						m_selectedNode = e->Node;
						//this.SelectedNode = e.Node;
						Rectangle r = this->RectangleToScreen(this->ClientRectangle);
						m_contextMenu->Show(r.Left + e->X, r.Top + e->Y);
					}
				}
			}

			void ProjectionTreeView::m_contextMenu_ItemClicked(Object ^sender, ToolStripItemClickedEventArgs ^e)
			{
				m_contextMenu->Hide();
				Application::DoEvents();
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//				switch (e.ClickedItem.Text)
//ORIGINAL LINE: case CONTEXT_ADD_TO_FAVORITE:
				if (e->ClickedItem->Text == CONTEXT_ADD_TO_FAVORITE)
				{
						AddProjectionToFavorite(dynamic_cast<CoordinateSystem^>(m_selectedNode->Tag));
				}
//ORIGINAL LINE: case CONTEXT_SHOW_PROPERTIES:
				else if (e->ClickedItem->Text == CONTEXT_SHOW_PROPERTIES)
				{
						ShowProjectionProperties(dynamic_cast<CoordinateSystem^>(m_selectedNode->Tag));
				}
//ORIGINAL LINE: case CONTEXT_REMOVE_FROM_FAVORITE:
				else if (e->ClickedItem->Text == CONTEXT_REMOVE_FROM_FAVORITE)
				{
						RemoveFromFavorite(dynamic_cast<CoordinateSystem^>(m_selectedNode->Tag));
				}
			}

			void ProjectionTreeView::RemoveFromFavorite(CoordinateSystem ^cs)
			{
				if (cs != nullptr && m_mapWin != nullptr)
				{
					IList<int> ^list = m_mapWin->ApplicationInfo.FavoriteProjections;
					for (int i = 0; i < list->Count; i++)
					{
						if (list[i] == cs->Code)
						{
							list->RemoveAt(i);
							break;
						}
					}

					UpdateFavoriteList();
				}
			}

			void ProjectionTreeView::AddProjectionToFavorite(CoordinateSystem ^cs)
			{
				if (cs == nullptr)
				{
					MessageBox::Show("cs is null");
					return;
				}

				if (m_mapWin != nullptr)
				{
					IList<int> ^list = m_mapWin->ApplicationInfo.FavoriteProjections;
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
					if (list->Where((prj) =>
					{
						return prj == cs->Code;
					}).Count() == 0)
					{
						list->Add(cs->Code);

						UpdateFavoriteList();
					}
					else
					{

						MessageBox::Show("Projection is added to the list already", "Projection exists", MessageBoxButtons::OK, MessageBoxIcon::Information);
					}
				}
			}

			void ProjectionTreeView::UpdateFavoriteList()
			{
				this->SuspendLayout();

				TreeNode ^nodeFavorite = this->Nodes[NODE_FAVORITE];
				if (nodeFavorite != nullptr)
				{
					this->Nodes->Remove(nodeFavorite);
				}

				nodeFavorite = this->Nodes->Add(NODE_FAVORITE, NODE_FAVORITE, ICON_FOLDER);

				if (m_mapWin != nullptr)
				{
					TreeNode ^nodeGeographical = nodeFavorite->Nodes->Add(NODE_GEOGRAPHICAL, NODE_GEOGRAPHICAL, ICON_FOLDER);
					TreeNode ^nodeProjected = nodeFavorite->Nodes->Add(NODE_PROJECTED, NODE_PROJECTED, ICON_FOLDER);

					IList<int> ^list = m_mapWin->ApplicationInfo.FavoriteProjections;
					if (list != nullptr)
					{
						int count = 0;
						// geographical
						IEnumerable<GeographicCS^> ^results = from gcs in m_database->GeographicCS from code in list orderby gcs->Name where gcs->Code == code select(gcs);
						for each (GeographicCS ^gcs in results)
						{
							TreeNode ^nodeGcs = nodeGeographical->Nodes->Add(gcs->Code.ToString(), gcs->Name, ICON_GLOBE);
							nodeGcs->Tag = gcs;
							count++;
						}

						// projected
						IEnumerable<ProjectedCS^> ^results2 = from pcs in m_database->ProjectedCS from code in list orderby pcs->Name where pcs->Code == code select(pcs);
						for each (ProjectedCS ^pcs in results2)
						{
							TreeNode ^nodePcs = nodeProjected->Nodes->Add(pcs->Code.ToString(), pcs->Name, ICON_MAP);
							nodePcs->Tag = pcs;
							count++;
						}

						nodeFavorite->ExpandAll();
						TreeNode ^nodeWorld = this->Nodes[NODE_WORLD];
						if (nodeWorld != nullptr && count < 5)
						{
							nodeWorld->Expand();
						}
					}
				}

				this->ResumeLayout();
			}

			ProjectionDatabase ^ProjectionTreeView::Database::get()
			{
				return m_database;
			}

			CoordinateSystem ^ProjectionTreeView::SelectedCoordinateSystem::get()
			{
				if (this->SelectedNode == nullptr)
				{
					return nullptr;
				}
				else
				{
					if (this->SelectedNode->ImageIndex == ICON_GLOBE || this->SelectedNode->ImageIndex == ICON_MAP)
					{
						return dynamic_cast<CoordinateSystem^>(this->SelectedNode->Tag);
					}
				}
				return nullptr;
			}

			MapWinGIS::GeoProjection ^ProjectionTreeView::SelectedProjection::get()
			{
				CoordinateSystem ^cs = this->SelectedCoordinateSystem;
				if (cs == nullptr)
				{
					return nullptr;
				}
				else
				{
					MapWinGIS::GeoProjection ^proj = gcnew MapWinGIS::GeoProjection();
					if (proj->ImportFromEPSG(cs->Code))
					{
						return proj;
					}
					else
					{
						return nullptr;
					}
				}
			}

			List<GeographicCS^> ^ProjectionTreeView::CoordinateSystems::get()
			{
				return m_database->GeographicCS;
			}

			List<ProjectedCS^> ^ProjectionTreeView::Projections::get()
			{
				return m_database->ProjectedCS;
			}

			bool ProjectionTreeView::RefreshList()
			{
				int gcsCount, pcsCount;
				return this->RefreshList(BoundingBox(-180.0, 180.0, -90.0, 90.0), gcsCount, pcsCount);
			}

			bool ProjectionTreeView::RefreshList([System::Runtime::InteropServices::Out] int %gcsCount, [System::Runtime::InteropServices::Out] int %projCount)
			{
				return this->RefreshList(BoundingBox(-180.0, 180.0, -90.0, 90.0), gcsCount, projCount);
			}

			bool ProjectionTreeView::RefreshList(BoundingBox extents, [System::Runtime::InteropServices::Out] int %gcsCount, [System::Runtime::InteropServices::Out] int %projCount)
			{
				System::Diagnostics::Stopwatch ^watch = gcnew System::Diagnostics::Stopwatch();
				watch->Start();

				gcsCount = 0;
				projCount = 0;

				if (m_database == nullptr)
				{
					throw gcnew Exception("No database was specified to populate tree view");
				}

				this->SuspendLayout();
				this->Nodes->Clear();

				// limits coordinate systems to those which fall into extents
				bool showFullExtents = extents.xMin == -180.0 && extents.xMax == 180.0 && extents.yMin == -90.0 && extents.yMax == 90.0;
				this->ApplyExtents(extents, gcsCount, projCount);

				// adding top-most nodes
				TreeNode ^nodeUnspecified = this->Nodes->Add(NODE_UNSPECIFIED_DATUMS, NODE_UNSPECIFIED_DATUMS, ICON_FOLDER);
				TreeNode ^nodeWorld = this->Nodes->Add(NODE_WORLD, NODE_WORLD, ICON_FOLDER);

				// adding regions
				Hashtable ^dctRegions = gcnew Hashtable();
				auto listRegions = m_database->Regions.Where(AnonymousMethod20);
				for each (auto region in listRegions)
				{
					TreeNode ^nodeRegion = nodeWorld->Nodes->Add(region->Code.ToString(), region->Name->ToString(), ICON_FOLDER);
					dctRegions->Add(region->Code, nodeRegion);
				}

				// local GCS
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
				auto listRegions2 = m_database->Regions.Where((r) =>
				{
					return r::ParentCode > 1 && dctRegions->ContainsKey(r::ParentCode);
				});
				for each (auto region in listRegions2)
				{
					TreeNode ^nodeRegion = dynamic_cast<TreeNode^>(dctRegions[region->ParentCode]);
					TreeNode ^nodeSubregion = nodeRegion->Nodes->Add(region->Code.ToString(), region->Name->ToString(), ICON_FOLDER);
					dctRegions->Add(region->Code, nodeSubregion);

					auto listCountries = region->Countries.Where(AnonymousMethod21)->Where(AnonymousMethod22);
					for each (auto country in listCountries)
					{
						TreeNode ^nodeCountry = nullptr; // it's to difficult to determine whether the country should be shown

						for each (GeographicCS ^gcs in country->GeographicCS.Where(AnonymousMethod23)->OrderBy(AnonymousMethod24));
						{
							// when extents are limited, no need to show global systems for each country
							if (!showFullExtents && gcs->Type != GeographicalCSType::Local)
							{
								continue;
							}

							if (gcs->Type != GeographicalCSType::Local || m_dctLocalWithClassification->ContainsKey(gcs->Code))
							{
								List<ProjectedCS^> ^projections = gcnew List<ProjectedCS^>();
								for each (int code in country->ProjectedCS)
								{
									ProjectedCS ^pcs = gcs->ProjectionByCode(code);
									if (pcs != nullptr && pcs->IsActive)
									{
										projections->Add(pcs);
									}
								}

								if (projections->Count() > 0)
								{
									// country node will be added only here
									if (nodeCountry == nullptr)
									{
										nodeCountry = nodeSubregion->Nodes->Add(country->Code.ToString(), country->Name->ToString(), ICON_FOLDER);
									}

									TreeNode ^nodeGcs = nodeCountry->Nodes->Add(gcs->Code.ToString(), gcs->Name->ToString(), ICON_GLOBE);
									nodeGcs->Tag = gcs;
									this->AddProjections(nodeGcs, gcs, projections);
								}
							}
							else
							{
								if (nodeCountry == nullptr)
								{
									nodeCountry = nodeSubregion->Nodes->Add(country->Code.ToString(), country->Name->ToString(), ICON_FOLDER);
								}

								// local GCS should be added to country even if there is no projection specified
								TreeNode ^nodeGcs = nodeCountry->Nodes->Add(gcs->Code.ToString(), gcs->Name->ToString(), ICON_GLOBE);
								nodeGcs->Tag = gcs;

								for each (ProjectedCS ^pcs in gcs->Projections.OrderBy(AnonymousMethod25));
								{
									TreeNode ^nodePcs = nodeGcs->Nodes->Add(pcs->Code.ToString(), pcs->Name->ToString(), ICON_MAP);
									nodePcs->Tag = pcs;
								}
							}
						}
					}
				}

				// regional GCS
				auto list1 = m_database->GeographicCS.Where(AnonymousMethod26)->OrderBy(AnonymousMethod27);
				for each (auto gcs in list1)
				{
					TreeNode ^nodeRegion = dynamic_cast<TreeNode^>(dctRegions[gcs->RegionCode]);
					TreeNode ^nodeGcs = nodeRegion->Nodes->Add(gcs->Code.ToString(), gcs->Name->ToString(), ICON_GLOBE);
					nodeGcs->Tag = gcs;
					this->AddProjections(nodeGcs, gcs, gcs->Projections.Where(AnonymousMethod28));
				}

				// global GCS
				auto list2 = m_database->GeographicCS.Where(AnonymousMethod29)->OrderBy(AnonymousMethod30);
				for each (auto gcs in list2)
				{
					TreeNode ^nodeParent = gcs->Scope == SCOPE_NOT_RECOMMENDED || gcs->Name->ToLower()->StartsWith("unspecified") ? nodeUnspecified : nodeWorld;
					TreeNode ^nodeGcs = nodeParent->Nodes->Add(gcs->Code.ToString(), gcs->Name->ToString(), ICON_GLOBE);
					nodeGcs->Tag = gcs;
					this->AddProjections(nodeGcs, gcs, gcs->Projections.Where(AnonymousMethod31));
				}

				this->RemoveEmptyChilds(nodeWorld);

				this->UpdateFavoriteList();

				return true;
			}

			Object ^ProjectionTreeView::AnonymousMethod20(Object ^r)
			{
				return r->ParentCode == 1;
			}

			void ProjectionTreeView::AnonymousMethod21(Object ^cn)
			{
				cn->IsActive;
			}

			Object ^ProjectionTreeView::AnonymousMethod22(Object ^c)
			{
				return c->GeographicCS.Where(AnonymousMethod32)->Count() > 0;
			}

			void ProjectionTreeView::AnonymousMethod32(Object ^cs)
			{
				cs->IsActive;
			}

			void ProjectionTreeView::AnonymousMethod23(Object ^cs)
			{
				cs->IsActive;
			}

			void ProjectionTreeView::AnonymousMethod24(Object ^gcs)
			{
				gcs->Name;
			}

			void ProjectionTreeView::AnonymousMethod25(Object ^cs)
			{
				cs->Name;
			}

			Object ^ProjectionTreeView::AnonymousMethod26(Object ^cs)
			{
				return cs->Type == GeographicalCSType::Regional && cs->IsActive;
			}

			void ProjectionTreeView::AnonymousMethod27(Object ^cs)
			{
				cs->Name;
			}

			void ProjectionTreeView::AnonymousMethod28(Object ^cs)
			{
				!cs->Local;
			}

			Object ^ProjectionTreeView::AnonymousMethod29(Object ^cs)
			{
				return cs->Type == GeographicalCSType::Global && cs->IsActive;
			}

			void ProjectionTreeView::AnonymousMethod30(Object ^cs)
			{
				cs->Name;
			}

			void ProjectionTreeView::AnonymousMethod31(Object ^cs)
			{
				!cs->Local;
			}

			void ProjectionTreeView::AddProjections(TreeNode ^parentNode, GeographicCS ^gcs, IEnumerable<ProjectedCS^> ^projections)
			{
				if (m_dctUsaStates->Contains(gcs->Code))
				{
					array<String^> ^states = {"Alaska", "Alabama", "Arkansas", "Arizona", "California", "Colorado", "Connecticut", "District Columbia", "Delaware", "Florida", "Georgia", "Hawaii", "Iowa", "Idaho", "Illinois", "Indiana", "Kansas", "Kentucky", "Louisiana", "Massachusetts", "Maryland", "Maine", "Michigan", "Minnesota", "Missouri", "Mississippi", "Montana", "North Carolina", "North Dakota", "Nebraska", "New Hampshire", "New Jersey", "New Mexico", "Nevada", "New York", "Ohio", "Oklahoma", "Oregon", "Pennsylvania", "Rhode Island", "South Carolina", "South Dakota", "Tennessee", "Texas", "Utah", "Virginia", "Vermont", "Washington", "Wisconsin", "West Virginia", "Wyoming"};

					Hashtable ^dctStatePCS = gcnew Hashtable();
					TreeNode ^nodeStates = nullptr;
					for each (String ^state in states)
					{
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
						auto list = projections->Where((p) =>
						{
							p->Name->Contains(state);
						});
						if (list->Count() > 0)
						{
							if (nodeStates == nullptr)
							{
								nodeStates = parentNode->Nodes->Add("States", "States", ICON_FOLDER);
							}

							TreeNode ^nodeState = nodeStates->Nodes->Add(state, state, ICON_FOLDER);
							for each (ProjectedCS ^pcs in list)
							{
								TreeNode ^node = nodeState->Nodes->Add(pcs->Code.ToString(), pcs->Name, ICON_MAP);
								node->Tag = pcs;
								if (!dctStatePCS->ContainsKey(pcs->Code))
								{
									dctStatePCS->Add(pcs->Code, nullptr);
								}
							}
						}
					}

					// now process the rest as usual
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
					projections = projections->Where((p) =>
					{
						!dctStatePCS->ContainsKey(p::Code);
					});
				}

				if (gcs->Type != GeographicalCSType::Local || m_dctLocalWithClassification->ContainsKey(gcs->Code))
				{
					IEnumerable<String^> ^uniqueTypes = projections->Select(AnonymousMethod33)->Distinct()->OrderBy( AnonymousMethod34);
					if (uniqueTypes->Count() > 1)
					{
						for each (String ^type in uniqueTypes)
						{
							if (type != "")
							{
								TreeNode ^nodeType = parentNode->Nodes->Add(type->ToString(), type->ToString(), ICON_FOLDER);
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
								auto projList = projections->Select(AnonymousMethod35)->Where((c) =>
								{
									return c->ProjectionType == type;
								});
								for each (auto val in projList)
								{
									TreeNode ^nodePcs = nodeType->Nodes->Add(val->Code.ToString(), val->Name->ToString(), ICON_MAP);
									nodePcs->Tag = val;
								}
							}
						}
					}

					// adding projections with undefined type
					IEnumerable<ProjectedCS^> ^list = uniqueTypes->Count() > 1 ? projections->Where( AnonymousMethod36)->OrderBy( AnonymousMethod37) : projections->OrderBy( AnonymousMethod38);
					if (list->Count() > 0)
					{
						for each (ProjectedCS ^pcs in list)
						{
							TreeNode ^nodePcs = parentNode->Nodes->Add(pcs->Code.ToString(), pcs->Name->ToString(), ICON_MAP);
							nodePcs->Tag = pcs;
						}
					}
				}
				else
				{
					for each (ProjectedCS ^pcs in projections)
					{
						TreeNode ^nodePcs = parentNode->Nodes->Add(pcs->Code.ToString(), pcs->Name->ToString(), ICON_MAP);
						nodePcs->Tag = pcs;
					}
				}
			}

			void ProjectionTreeView::AnonymousMethod33(Object ^cs)
			{
				cs->ProjectionType;
			}

			Object ^ProjectionTreeView::AnonymousMethod34(Object ^t)
			{
				return t;
			}

			Object ^ProjectionTreeView::AnonymousMethod35(Object ^cs)
			{
				return cs;
			}

			Object ^ProjectionTreeView::AnonymousMethod36(Object ^c)
			{
				return c->ProjectionType == "";
			}

			void ProjectionTreeView::AnonymousMethod37(Object ^c)
			{
				c->Name;
			}

			void ProjectionTreeView::AnonymousMethod38(Object ^c)
			{
				c->Name;
			}

			void ProjectionTreeView::FireCoordinateSystemSelected(Territory ^cs)
			{
				CoordinateSystemSelected(cs);
			}

			void ProjectionTreeView::FireGeographicCSSelected(GeographicCS ^gcs)
			{
				GeographicCSSelected(gcs);
			}

			void ProjectionTreeView::FireProjectedCSSelected(ProjectedCS ^pcs)
			{
				ProjectedCSSelected(pcs);
			}

			void ProjectionTreeView::ProjectionTreeView_AfterSelect(Object ^sender, TreeViewEventArgs ^e)
			{
				if (e->Node != nullptr)
				{
					e->Node->SelectedImageIndex = e->Node->ImageIndex;
					switch (e->Node->ImageIndex)
					{
						case ICON_GLOBE:
						{
								GeographicCS ^gcs = dynamic_cast<GeographicCS^>(e->Node->Tag);
								FireGeographicCSSelected(gcs);
								FireCoordinateSystemSelected(safe_cast<Territory^>(gcs));
								break;
						}
						case ICON_MAP:
						{
								ProjectedCS ^pcs = dynamic_cast<ProjectedCS^>(e->Node->Tag);
								FireProjectedCSSelected(pcs);
								FireCoordinateSystemSelected(safe_cast<Territory^>(pcs));
								break;
						}
					}
				}
			}

			void ProjectionTreeView::ProjectionTreeView_BeforeExpand(Object ^sender, TreeViewCancelEventArgs ^e)
			{
				if (m_doubleClickWasDone)
				{
					e->Cancel = true;
					m_doubleClickWasDone = false;
					return;
				}

				if (e->Node != nullptr)
				{
					if (e->Node->ImageIndex == ICON_FOLDER)
					{
						e->Node->ImageIndex = ICON_FOLDER_OPEN;
						e->Node->SelectedImageIndex = ICON_FOLDER_OPEN;
					}
				}
			}

			void ProjectionTreeView::ProjectionTreeView_BeforeCollapse(Object ^sender, TreeViewCancelEventArgs ^e)
			{
				if (m_doubleClickWasDone)
				{
					e->Cancel = true;
					m_doubleClickWasDone = false;
					return;
				}

				if (e->Node != nullptr)
				{
					if (e->Node->ImageIndex == ICON_FOLDER_OPEN)
					{
						e->Node->ImageIndex = ICON_FOLDER;
						e->Node->SelectedImageIndex = ICON_FOLDER;
					}
				}
			}

			void ProjectionTreeView::ShowGCS(TreeNode ^node)
			{
				if (node->ImageIndex == ICON_FOLDER || node->ImageIndex == ICON_FOLDER_OPEN)
				{
					for each (TreeNode ^child in node->Nodes)
					{
						ShowGCS(child);
					}
					node->Expand();
				}
			}

			void ProjectionTreeView::ApplyExtents(BoundingBox extents, int %gcsCount, int %projCount)
			{
				gcsCount = 0;
				projCount = 0;

				for each (Territory ^cs in m_database->GeographicCS)
				{
					cs->IsActive = this->WithinExtents(extents, cs);
					if (cs->IsActive)
					{
						gcsCount++;
					}
				}

				for each (Territory ^cs in m_database->ProjectedCS)
				{
					cs->IsActive = this->WithinExtents(extents, cs);
					if (cs->IsActive)
					{
						projCount++;
					}
				}

				for each (Country ^country in m_database->Countries)
				{
					country->IsActive = this->WithinExtents(extents, country);
				}
			}

			bool ProjectionTreeView::WithinExtents(BoundingBox extents, Territory ^cs)
			{
				switch (m_selectionMode)
				{
					case SelectionMode::Include:
						// extents should cover coordinate system
						return extents.xMin <= cs->Left && extents.xMax >= cs->Right && extents.yMin <= cs->Bottom && extents.yMax >= cs->Top;
					case SelectionMode::IsIncluded:
						// coordinate system should cover extents
						return cs->Left <= extents.xMin && cs->Right >= extents.xMax && cs->Bottom <= extents.yMin && cs->Top >= extents.yMax;
					case SelectionMode::Intersection:
						// the case of intersection ( the non-intersection hypothesis is checked )
						return !(cs->Left > extents.xMax || cs->Right < extents.xMin || cs->Bottom > extents.yMax || cs->Top < extents.yMin);
					default:
						return true;
				}
			}

			void ProjectionTreeView::RemoveEmptyChilds(TreeNode ^node)
			{
				if (node == nullptr)
				{
					return;
				}

				for (int i = node->Nodes->Count - 1; i >= 0; i--)
				{
					TreeNode ^child = node->Nodes[i];
					// the end of branch; delete it if it is a folder
					if (child->Nodes->Count == 0)
					{
						if (child->ImageIndex == ICON_FOLDER || child->ImageIndex == ICON_FOLDER_OPEN)
						{
							child->Remove();
						}
					}
					else
					{
						RemoveEmptyChilds(child);

						// if all the branch was removed, delete the node as well
						if (child->Nodes->Count == 0)
						{
							if (child->ImageIndex == ICON_FOLDER || child->ImageIndex == ICON_FOLDER_OPEN)
							{
								child->Remove();
							}
						}
					}
				}
			}

			void ProjectionTreeView::DefWndProc(Message %m)
			{
				m_doubleClickWasDone = (m.Msg == 515); // WM_LBUTTONDBLCLK
				TreeView::DefWndProc(m);
			}

			void ProjectionTreeView::ProjectionTreeView_NodeMouseDoubleClick(Object ^sender, TreeNodeMouseClickEventArgs ^e)
			{
				this->ShowProjectionProperties(dynamic_cast<CoordinateSystem^>(this->SelectedNode->Tag));
			}

			void ProjectionTreeView::ShowProjectionProperties(int Code)
			{
				for each (GeographicCS ^gcs in m_database->GeographicCS)
				{
					if (gcs->Code == Code)
					{
						ShowProjectionProperties(safe_cast<CoordinateSystem^>(gcs));
						return;
					}
				}

				for each (ProjectedCS ^pcs in m_database->ProjectedCS)
				{
					if (pcs->Code == Code)
					{
						ShowProjectionProperties(safe_cast<CoordinateSystem^>(pcs));
						return;
					}
				}
			}

			void ProjectionTreeView::ShowProjectionProperties(CoordinateSystem ^proj)
			{
				if (proj != nullptr)
				{
					frmProjectionProperties ^form = gcnew frmProjectionProperties(proj, m_database);
					form->tabControl1->SelectedIndex = m_propertiesTab;
					if (form->ShowDialog() == DialogResult::OK)
					{
						m_propertiesTab = form->tabControl1.SelectedIndex;
					}
					delete form;
				}
			}

			void ProjectionTreeView::SelectNodeByCode(int code)
			{
				TreeNode ^node = gcnew TreeNode();
				this->Seek(this->Nodes, code, node->Nodes);

				MessageBox::Show("Found: " + node->Nodes->Count.ToString());
			}

			void ProjectionTreeView::Seek(TreeNodeCollection ^nodes, int code, TreeNodeCollection ^results)
			{
				for each (TreeNode ^node in nodes)
				{
					if (node->ImageIndex == ICON_GLOBE || node->ImageIndex == ICON_MAP)
					{
						//if (Convert.ToInt32(node.Tag) == code)
						//{
						//    results.Add(node);
						//}
					}
					else
					{
						this->Seek(node->Nodes, code, results);
					}
				}
			}

			void ProjectionTreeView::InitializeComponent()
			{
				this->SuspendLayout();
				this->ResumeLayout(false);

			}
		}
	}
}