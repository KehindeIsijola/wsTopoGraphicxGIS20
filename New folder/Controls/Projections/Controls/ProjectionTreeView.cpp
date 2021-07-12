#include "ProjectionTreeView.h"
#include "../Classes/ProjectionDatabase.h"
#include "../../../MapWinInterfaces/Interfaces.h"
#include "../../Properties/Resources.Designer.h"
#include "../../Data/DataProvider.h"
#include "../Classes/ProjectionClasses.h"
#include "../Forms/MapWindow.Controls.Projections.frmProjectionProperties.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			BoundingBox::BoundingBox(double minX, double maxX, double minY, double maxY)
			{
				xMin = minX;
				yMin = minY;
				xMax = maxX;
				yMax = maxY;
			}

const std::wstring ProjectionTreeView::NODE_UNSPECIFIED_DATUMS = L"Unspecified datums";
const std::wstring ProjectionTreeView::NODE_WORLD = L"WORLD";
const std::wstring ProjectionTreeView::NODE_FAVORITE = L"Favorite";
const std::wstring ProjectionTreeView::NODE_GEOGRAPHICAL = L"Geographical";
const std::wstring ProjectionTreeView::NODE_PROJECTED = L"Projected";

			ProjectionTreeView::ProjectionTreeView()
			{
				this->setImageList(this->CreateImageList());

				CreateContextMenu();

				m_dctLocalWithClassification = new Hashtable();
				std::vector<int> codes = {4617, 4214, 4490, 4555, 4610, 4612, 4301, 4755, 4283, 4200};
				for (auto code : codes)
				{
					m_dctLocalWithClassification->Add(code, nullptr);
				}

				m_dctUsaStates = new Hashtable();
				std::vector<int> codes2 = {4267, 4269, 4152, 4759};
				for (auto code : codes2)
				{
					m_dctUsaStates->Add(code, nullptr);
				}

				this->SetEventHandlers();
			}

			void ProjectionTreeView::SetEventHandlers()
			{
				this->BeforeCollapse += new TreeViewCancelEventHandler(ProjectionTreeView_BeforeCollapse);
				this->BeforeExpand += new TreeViewCancelEventHandler(ProjectionTreeView_BeforeExpand);
				this->AfterSelect += new TreeViewEventHandler(ProjectionTreeView_AfterSelect);
				this->NodeMouseDoubleClick += new System::Windows::Forms::TreeNodeMouseClickEventHandler(this->ProjectionTreeView_NodeMouseDoubleClick);
				this->NodeMouseClick += new TreeNodeMouseClickEventHandler(ProjectionTreeView_NodeMouseClick);
			}

			ImageList *ProjectionTreeView::CreateImageList()
			{
				ImageList *list = new ImageList();
				list->ColorDepth = ColorDepth::Depth24Bit;

				Bitmap *bmp = new Bitmap(MapWindow::Controls::Properties::Resources::getfolder(), Size(16, 16));
				list->Images->Add(bmp);

				bmp = new Bitmap(MapWindow::Controls::Properties::Resources::getfolder_open(), Size(16, 16));
				list->Images->Add(bmp);

				bmp = new Bitmap(MapWindow::Controls::Properties::Resources::getglobe(), Size(16, 16));
				list->Images->Add(bmp);

				bmp = new Bitmap(MapWindow::Controls::Properties::Resources::getmap(), Size(16, 16));
				list->Images->Add(bmp);

				bmp = new Bitmap(MapWindow::Controls::Properties::Resources::getmap_add(), Size(16, 16));
				list->Images->Add(bmp);

				bmp = new Bitmap(MapWindow::Controls::Properties::Resources::getmap_delete(), Size(16, 16));
				list->Images->Add(bmp);

				return list;
			}

			bool ProjectionTreeView::InitializeByExePath(const std::wstring &executablePath, MapWindow::Interfaces::IMapWin *mapWin)
			{
				std::wstring path = FileSystem::getDirectoryName(executablePath) + LR"(\Projections\)";
				if (!FileSystem::directoryExists(path))
				{
					MessageBox::Show(L"Projections folder isn't found: " + path);
					return false;
				}

				std::vector<std::wstring> files = Directory::GetFiles(path, L"*.mdb");
				if (files.size() != 1)
				{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					MessageBox::Show(L"A single database is expected. " + files.size().ToString() + L" databases are found." + L"\r\n" + L"Path : " + path + L"\r\n");
					return false;
				}
				else
				{
					this->Initialize(files[0], mapWin);
					return true;
				}
			}

			bool ProjectionTreeView::Initialize(const std::wstring &databaseName, MapWindow::Interfaces::IMapWin *mapWin)
			{
				m_mapWin = mapWin; // null is acceptable as well
				try
				{
					MapWindow::Data::SQLiteProvider tempVar();
					m_database = new ProjectionDatabase(databaseName, &tempVar);
				}
				catch (const std::runtime_error &ex)
				{
					MessageBox::Show(ex.what());
					return false;
				}
				return true;
			}

			bool ProjectionTreeView::Initialize(ProjectionDatabase *database, MapWindow::Interfaces::IMapWin *mapWin)
			{
				m_mapWin = mapWin; // null is acceptable as well

				if (database->getName() == L"")
				{
					return false;
				}

				this->m_database = database;
				return true;
			}

const std::wstring ProjectionTreeView::CONTEXT_ADD_TO_FAVORITE = L"Add to Favorite";
const std::wstring ProjectionTreeView::CONTEXT_REMOVE_FROM_FAVORITE = L"Remove from Favorite";
const std::wstring ProjectionTreeView::CONTEXT_SHOW_PROPERTIES = L"Properties";
const std::wstring ProjectionTreeView::CONTEXT_NODE_EXPAND = L"Node Expand";
const std::wstring ProjectionTreeView::CONTEXT_NODE_COLLAPSE = L"Node Collapse";

			void ProjectionTreeView::CreateContextMenu()
			{
				m_contextMenu = new ContextMenuStrip();
				m_contextMenu->ImageList = this->getImageList();
				m_contextMenu->Items->Add(CONTEXT_ADD_TO_FAVORITE)->ImageIndex = ICON_PLUS;
				m_contextMenu->Items->Add(CONTEXT_REMOVE_FROM_FAVORITE)->ImageIndex = ICON_MINUS;
				ToolStripSeparator tempVar();
				m_contextMenu->Items->Add(&tempVar);
				m_contextMenu->Items->Add(CONTEXT_SHOW_PROPERTIES);
				for (auto item : m_contextMenu->Items)
				{
					item->Name = item->Text;
				}

				m_contextMenu->ItemClicked += new ToolStripItemClickedEventHandler(m_contextMenu_ItemClicked);
			}

			void ProjectionTreeView::ProjectionTreeView_NodeMouseClick(std::any sender, TreeNodeMouseClickEventArgs *e)
			{
				if (e->Button == getMouseButtons()::Right)
				{
					if (e->Node != nullptr)
					{
						this->setSelectedNode(e->Node);
					}

					if (e->Node->ImageIndex == ICON_GLOBE || e->Node->ImageIndex == ICON_MAP)
					{
						TreeNode *nodeFavorite = this->getNodes()[NODE_FAVORITE];
						TreeNode *nodeProjected = nodeFavorite->Nodes[NODE_PROJECTED];
						TreeNode *nodeGeograpical = nodeFavorite->Nodes[NODE_GEOGRAPHICAL];

						bool favorite = e->Node->Parent == nodeProjected || e->Node->Parent == nodeGeograpical;
						m_contextMenu->Items[CONTEXT_ADD_TO_FAVORITE]->Visible = !favorite;
						m_contextMenu->Items[CONTEXT_REMOVE_FROM_FAVORITE]->Visible = favorite;

						m_selectedNode = e->Node;
						//this.SelectedNode = e.Node;
						Rectangle r = this->RectangleToScreen(this->getClientRectangle());
						m_contextMenu->Show(r.Left + e->X, r.Top + e->Y);
					}
				}
			}

			void ProjectionTreeView::m_contextMenu_ItemClicked(std::any sender, ToolStripItemClickedEventArgs *e)
			{
				m_contextMenu->Hide();
				Application::DoEvents();
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//				switch (e.ClickedItem.Text)
//ORIGINAL LINE: case CONTEXT_ADD_TO_FAVORITE:
				if (e->ClickedItem->Text == CONTEXT_ADD_TO_FAVORITE)
				{
						AddProjectionToFavorite(dynamic_cast<CoordinateSystem*>(m_selectedNode->Tag));
				}
//ORIGINAL LINE: case CONTEXT_SHOW_PROPERTIES:
				else if (e->ClickedItem->Text == CONTEXT_SHOW_PROPERTIES)
				{
						ShowProjectionProperties(dynamic_cast<CoordinateSystem*>(m_selectedNode->Tag));
				}
//ORIGINAL LINE: case CONTEXT_REMOVE_FROM_FAVORITE:
				else if (e->ClickedItem->Text == CONTEXT_REMOVE_FROM_FAVORITE)
				{
						RemoveFromFavorite(dynamic_cast<CoordinateSystem*>(m_selectedNode->Tag));
				}
			}

			void ProjectionTreeView::RemoveFromFavorite(CoordinateSystem *cs)
			{
				if (cs != nullptr && m_mapWin != nullptr)
				{
					std::vector<int> &list = m_mapWin->getApplicationInfo()->getFavoriteProjections();
					for (int i = 0; i < list.size(); i++)
					{
						if (list[i] == cs->Code)
						{
							list.erase(list.begin() + i);
							break;
						}
					}

					UpdateFavoriteList();
				}
			}

			void ProjectionTreeView::AddProjectionToFavorite(CoordinateSystem *cs)
			{
				if (cs == nullptr)
				{
					MessageBox::Show(L"cs is null");
					return;
				}

				if (m_mapWin != nullptr)
				{
					std::vector<int> &list = m_mapWin->getApplicationInfo()->getFavoriteProjections();
					if (list.Where([&] (std::any prj)
					{
						return prj == cs->Code;
					})->Count() == 0)
					{
						list.push_back(cs->Code);

						UpdateFavoriteList();
					}
					else
					{

						MessageBox::Show(L"Projection is added to the list already", L"Projection exists", MessageBoxButtons::OK, MessageBoxIcon::Information);
					}
				}
			}

			void ProjectionTreeView::UpdateFavoriteList()
			{
				this->SuspendLayout();

				TreeNode *nodeFavorite = this->getNodes()[NODE_FAVORITE];
				if (nodeFavorite != nullptr)
				{
					this->getNodes()->Remove(nodeFavorite);
				}

				nodeFavorite = this->getNodes()->Add(NODE_FAVORITE, NODE_FAVORITE, ICON_FOLDER);

				if (m_mapWin != nullptr)
				{
					TreeNode *nodeGeographical = nodeFavorite->Nodes->Add(NODE_GEOGRAPHICAL, NODE_GEOGRAPHICAL, ICON_FOLDER);
					TreeNode *nodeProjected = nodeFavorite->Nodes->Add(NODE_PROJECTED, NODE_PROJECTED, ICON_FOLDER);

					std::vector<int> &list = m_mapWin->getApplicationInfo()->getFavoriteProjections();
					if (list.size() > 0)
					{
						int count = 0;
						// geographical
						std::vector<GeographicCS*> results = from gcs in m_database->getGeographicCS() from code in list orderby gcs->Name where gcs->Code == code select(gcs);
						for (auto gcs : results)
						{
							TreeNode *nodeGcs = nodeGeographical->Nodes->Add(std::to_wstring(gcs->Code), gcs->Name, ICON_GLOBE);
							nodeGcs->Tag = gcs;
							count++;
						}

						// projected
						std::vector<ProjectedCS*> results2 = from pcs in m_database->getProjectedCS() from code in list orderby pcs->Name where pcs->Code == code select(pcs);
						for (auto pcs : results2)
						{
							TreeNode *nodePcs = nodeProjected->Nodes->Add(std::to_wstring(pcs->Code), pcs->Name, ICON_MAP);
							nodePcs->Tag = pcs;
							count++;
						}

						nodeFavorite->ExpandAll();
						TreeNode *nodeWorld = this->getNodes()[NODE_WORLD];
						if (nodeWorld != nullptr && count < 5)
						{
							nodeWorld->Expand();
						}
					}
				}

				this->ResumeLayout();
			}

			ProjectionDatabase *ProjectionTreeView::getDatabase() const
			{
				return m_database;
			}

			CoordinateSystem *ProjectionTreeView::getSelectedCoordinateSystem() const
			{
				if (this->getSelectedNode() == nullptr)
				{
					return nullptr;
				}
				else
				{
					if (this->getSelectedNode()->ImageIndex == ICON_GLOBE || this->getSelectedNode()->ImageIndex == ICON_MAP)
					{
						return dynamic_cast<CoordinateSystem*>(this->getSelectedNode()->Tag);
					}
				}
				return nullptr;
			}

			MapWinGIS::GeoProjection *ProjectionTreeView::getSelectedProjection() const
			{
				CoordinateSystem *cs = this->getSelectedCoordinateSystem();
				if (cs == nullptr)
				{
					return nullptr;
				}
				else
				{
					MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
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

			std::vector<GeographicCS*> ProjectionTreeView::getCoordinateSystems() const
			{
				return m_database->getGeographicCS();
			}

			std::vector<ProjectedCS*> ProjectionTreeView::getProjections() const
			{
				return m_database->getProjectedCS();
			}

			bool ProjectionTreeView::RefreshList()
			{
				int gcsCount, pcsCount;
				return this->RefreshList(BoundingBox(-180.0, 180.0, -90.0, 90.0), gcsCount, pcsCount);
			}

			bool ProjectionTreeView::RefreshList(int &gcsCount, int &projCount)
			{
				return this->RefreshList(BoundingBox(-180.0, 180.0, -90.0, 90.0), gcsCount, projCount);
			}

			bool ProjectionTreeView::RefreshList(BoundingBox extents, int &gcsCount, int &projCount)
			{
				System::Diagnostics::Stopwatch *watch = new System::Diagnostics::Stopwatch();
				watch->Start();

				gcsCount = 0;
				projCount = 0;

				if (m_database == nullptr)
				{
					throw std::runtime_error("No database was specified to populate tree view");
				}

				this->SuspendLayout();
				this->getNodes()->Clear();

				// limits coordinate systems to those which fall into extents
				bool showFullExtents = extents.xMin == -180.0 && extents.xMax == 180.0 && extents.yMin == -90.0 && extents.yMax == 90.0;
				this->ApplyExtents(extents, gcsCount, projCount);

				// adding top-most nodes
				TreeNode *nodeUnspecified = this->getNodes()->Add(NODE_UNSPECIFIED_DATUMS, NODE_UNSPECIFIED_DATUMS, ICON_FOLDER);
				TreeNode *nodeWorld = this->getNodes()->Add(NODE_WORLD, NODE_WORLD, ICON_FOLDER);

				// adding regions
				Hashtable *dctRegions = new Hashtable();
				auto listRegions = m_database->getRegions().Where([&] (std::any r)
				{
					return r->ParentCode == 1;
				});
				for (auto region : listRegions)
				{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					TreeNode *nodeRegion = nodeWorld->Nodes->Add(region->Code.ToString(), region->Name->ToString(), ICON_FOLDER);
					dctRegions->Add(region->Code, nodeRegion);
				}

				// local GCS
				auto listRegions2 = m_database->getRegions().Where([&] (std::any r)
				{
					return r::ParentCode > 1 && dctRegions->ContainsKey(r::ParentCode);
				});
				for (auto region : listRegions2)
				{
					TreeNode *nodeRegion = dynamic_cast<TreeNode*>(dctRegions[region->ParentCode]);
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					TreeNode *nodeSubregion = nodeRegion->Nodes->Add(region->Code.ToString(), region->Name->ToString(), ICON_FOLDER);
					dctRegions->Add(region->Code, nodeSubregion);

					auto listCountries = region->Countries.Where([&] (std::any cn)
					{
						cn::IsActive;
					})->Where([&] (std::any c)
					{
						return c::GeographicCS::Where([&] (std::any cs)
						{
							cs::IsActive;
						})->Count() > 0;
					});
					for (auto country : listCountries)
					{
						TreeNode *nodeCountry = nullptr; // it's to difficult to determine whether the country should be shown

						for (GeographicCS *gcs : country->GeographicCS.Where([&] (std::any cs)
						{
							cs::IsActive;
						})->OrderBy([&] (std::any gcs)
						{
							gcs->Name;
						}))
						{

							if (gcs::Type != GeographicalCSType::Local || m_dctLocalWithClassification->ContainsKey(gcs::Code))
							{
								std::vector<ProjectedCS*> projections;
								for (int code : country->ProjectedCS)
								{
									ProjectedCS *pcs = gcs::ProjectionByCode(code);
									if (pcs != nullptr && pcs->IsActive)
									{
										projections.push_back(pcs);
									}
								}

								if (projections.size()() > 0)
								{
									// country node will be added only here
									if (nodeCountry == nullptr)
									{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
										nodeCountry = nodeSubregion->Nodes->Add(country->Code.ToString(), country->Name->ToString(), ICON_FOLDER);
									}

//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
									TreeNode *nodeGcs = nodeCountry->Nodes->Add(gcs::Code.ToString(), gcs->Name->ToString(), ICON_GLOBE);
									nodeGcs->Tag = gcs;
									this->AddProjections(nodeGcs, gcs, projections);
								}
							}
							else
							{
								if (nodeCountry == nullptr)
								{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
									nodeCountry = nodeSubregion->Nodes->Add(country->Code.ToString(), country->Name->ToString(), ICON_FOLDER);
								}

								// local GCS should be added to country even if there is no projection specified
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
								TreeNode *nodeGcs = nodeCountry->Nodes->Add(gcs::Code.ToString(), gcs->Name->ToString(), ICON_GLOBE);
								nodeGcs->Tag = gcs;

								for (ProjectedCS *pcs : gcs::Projections::OrderBy([&] (std::any cs)
								{
									cs->Name;
								}))
								{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
									TreeNode *nodePcs = nodeGcs->Nodes->Add(pcs::Code.ToString(), pcs->Name->ToString(), ICON_MAP);
									nodePcs->Tag = pcs;
								}
							}
						}
					}
				}
			}

			private *ProjectionTreeView::foreach(var gcs in *list1)
			{
				TreeNode *nodeRegion = dynamic_cast<TreeNode*>(dctRegions[gcs::RegionCode]);
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
				TreeNode *nodeGcs = nodeRegion->Nodes->Add(gcs::Code.ToString(), gcs->Name->ToString(), ICON_GLOBE);
				nodeGcs->Tag = gcs;
				this->AddProjections(nodeGcs, gcs, gcs::Projections::Where([&] (std::any cs)
				{
					!cs::Local;
				}));
			}

			private *ProjectionTreeView::foreach(var gcs in *list2)
			{
				TreeNode *nodeParent = gcs->Scope == SCOPE_NOT_RECOMMENDED || gcs->Name->ToLower()->StartsWith(L"unspecified") ? nodeUnspecified : nodeWorld;
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
				TreeNode *nodeGcs = nodeParent->Nodes->Add(gcs::Code.ToString(), gcs->Name->ToString(), ICON_GLOBE);
				nodeGcs->Tag = gcs;
				this->AddProjections(nodeGcs, gcs, gcs::Projections::Where([&] (std::any cs)
				{
					!cs::Local;
				}));
			}

			private void <missing_class_definition>::AddProjections(TreeNode *parentNode, GeographicCS *gcs, std::vector<ProjectedCS*> &projections)
			{
				if (m_dctUsaStates->Contains(gcs->Code))
				{
					std::vector<std::wstring> states = {L"Alaska", L"Alabama", L"Arkansas", L"Arizona", L"California", L"Colorado", L"Connecticut", L"District Columbia", L"Delaware", L"Florida", L"Georgia", L"Hawaii", L"Iowa", L"Idaho", L"Illinois", L"Indiana", L"Kansas", L"Kentucky", L"Louisiana", L"Massachusetts", L"Maryland", L"Maine", L"Michigan", L"Minnesota", L"Missouri", L"Mississippi", L"Montana", L"North Carolina", L"North Dakota", L"Nebraska", L"New Hampshire", L"New Jersey", L"New Mexico", L"Nevada", L"New York", L"Ohio", L"Oklahoma", L"Oregon", L"Pennsylvania", L"Rhode Island", L"South Carolina", L"South Dakota", L"Tennessee", L"Texas", L"Utah", L"Virginia", L"Vermont", L"Washington", L"Wisconsin", L"West Virginia", L"Wyoming"};

					Hashtable *dctStatePCS = new Hashtable();
					TreeNode *nodeStates = nullptr;
					for (auto state : states)
					{
						auto list = projections.Where([&] (std::any p)
						{
							p->Name->Contains(state);
						});
						if (list->Count() > 0)
						{
							if (nodeStates == nullptr)
							{
								nodeStates = parentNode->Nodes->Add(L"States", L"States", ICON_FOLDER);
							}

							TreeNode *nodeState = nodeStates->Nodes->Add(state, state, ICON_FOLDER);
							for (auto pcs : list)
							{
								TreeNode *node = nodeState->Nodes->Add(std::to_wstring(pcs->Code), pcs->Name, ICON_MAP);
								node->Tag = pcs;
								if (!dctStatePCS->ContainsKey(pcs->Code))
								{
									dctStatePCS->Add(pcs->Code, nullptr);
								}
							}
						}
					}

					// now process the rest as usual
					projections = projections.Where([&] (std::any p)
					{
						!dctStatePCS->ContainsKey(p::Code);
					});
				}

				if (gcs->Type != GeographicalCSType::Local || m_dctLocalWithClassification->ContainsKey(gcs->Code))
				{
					std::vector<std::wstring> uniqueTypes = projections.Select([&] (std::any cs)
					{
						cs::ProjectionType;
					})->Distinct()->OrderBy([&] (std::any t)
					{
						return t;
					});
					if (uniqueTypes.size()() > 1)
					{
						for (auto type : uniqueTypes)
						{
							if (type != L"")
							{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
								TreeNode *nodeType = parentNode->Nodes->Add(type.ToString(), type.ToString(), ICON_FOLDER);
								auto projList = projections.Select([&] (std::any cs)
								{
									return cs;
								})->Where([&] (std::any c)
								{
									return c->ProjectionType == type;
								});
								for (auto val : projList)
								{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
									TreeNode *nodePcs = nodeType->Nodes->Add(val->Code.ToString(), val->Name->ToString(), ICON_MAP);
									nodePcs->Tag = val;
								}
							}
						}
					}

					// adding projections with undefined type
					std::vector<ProjectedCS*> list = uniqueTypes.size()() > 1 ? projections.Where([&] (std::any c)
					{
						return c->ProjectionType == L"";
					})->OrderBy([&] (std::any c)
					{
						c->Name;
					}) : projections.OrderBy([&] (std::any c)
					{
						c->Name;
					});
					if (list.size()() > 0)
					{
						for (auto pcs : list)
						{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
							TreeNode *nodePcs = parentNode->Nodes->Add(std::to_wstring(pcs->Code), pcs->Name->ToString(), ICON_MAP);
							nodePcs->Tag = pcs;
						}
					}
				}
				else
				{
					for (auto pcs : projections)
					{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						TreeNode *nodePcs = parentNode->Nodes->Add(std::to_wstring(pcs->Code), pcs->Name->ToString(), ICON_MAP);
						nodePcs->Tag = pcs;
					}
				}
			}

			internal void <missing_class_definition>::FireCoordinateSystemSelected(Territory *cs)
			{
				if (CoordinateSystemSelected != nullptr)
				{
					CoordinateSystemSelected(cs);
				}
			}

			internal void <missing_class_definition>::FireGeographicCSSelected(GeographicCS *gcs)
			{
				if (GeographicCSSelected != nullptr)
				{
					GeographicCSSelected(gcs);
				}
			}

			internal void <missing_class_definition>::FireProjectedCSSelected(ProjectedCS *pcs)
			{
				if (ProjectedCSSelected != nullptr)
				{
					ProjectedCSSelected(pcs);
				}
			}

			private void <missing_class_definition>::ProjectionTreeView_AfterSelect(std::any sender, TreeViewEventArgs *e)
			{
				if (e->Node != nullptr)
				{
					e->Node->SelectedImageIndex = e->Node->ImageIndex;
					switch (e->Node->ImageIndex)
					{
						case ICON_GLOBE:
						{
								GeographicCS *gcs = dynamic_cast<GeographicCS*>(e->Node->Tag);
								FireGeographicCSSelected(gcs);
								FireCoordinateSystemSelected(static_cast<Territory*>(gcs));
								break;
						}
						case ICON_MAP:
						{
								ProjectedCS *pcs = dynamic_cast<ProjectedCS*>(e->Node->Tag);
								FireProjectedCSSelected(pcs);
								FireCoordinateSystemSelected(static_cast<Territory*>(pcs));
								break;
						}
					}
				}
			}

			private void <missing_class_definition>::ProjectionTreeView_BeforeExpand(std::any sender, TreeViewCancelEventArgs *e)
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

			private void <missing_class_definition>::ProjectionTreeView_BeforeCollapse(std::any sender, TreeViewCancelEventArgs *e)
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

			private void <missing_class_definition>::ShowGCS(TreeNode *node)
			{
				if (node->ImageIndex == ICON_FOLDER || node->ImageIndex == ICON_FOLDER_OPEN)
				{
					for (auto child : node->Nodes)
					{
						ShowGCS(child);
					}
					node->Expand();
				}
			}

			private void <missing_class_definition>::ApplyExtents(BoundingBox extents, int &gcsCount, int &projCount)
			{
				gcsCount = 0;
				projCount = 0;

				for (Territory *cs : m_database::GeographicCS)
				{
					cs->IsActive = this->WithinExtents(extents, cs);
					if (cs->IsActive)
					{
						gcsCount++;
					}
				}

				for (Territory *cs : m_database::ProjectedCS)
				{
					cs->IsActive = this->WithinExtents(extents, cs);
					if (cs->IsActive)
					{
						projCount++;
					}
				}

				for (Country *country : m_database::Countries)
				{
					country->IsActive = this->WithinExtents(extents, country);
				}
			}

			private bool <missing_class_definition>::WithinExtents(BoundingBox extents, Territory *cs)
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

			private void <missing_class_definition>::RemoveEmptyChilds(TreeNode *node)
			{
				if (node == nullptr)
				{
					return;
				}

				for (int i = node->Nodes->Count - 1; i >= 0; i--)
				{
					TreeNode *child = node->Nodes[i];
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

			protected void <missing_class_definition>::DefWndProc(Message &m)
			{
				m_doubleClickWasDone = (m.Msg == 515); // WM_LBUTTONDBLCLK
				__super::DefWndProc(m);
			}

			private void <missing_class_definition>::ProjectionTreeView_NodeMouseDoubleClick(std::any sender, TreeNodeMouseClickEventArgs *e)
			{
				this->ShowProjectionProperties(dynamic_cast<CoordinateSystem*>(this->SelectedNode->Tag));
			}

			public void <missing_class_definition>::ShowProjectionProperties(int Code)
			{
				for (GeographicCS *gcs : m_database::GeographicCS)
				{
					if (gcs->Code == Code)
					{
						ShowProjectionProperties(static_cast<CoordinateSystem*>(gcs));
						return;
					}
				}

				for (ProjectedCS *pcs : m_database::ProjectedCS)
				{
					if (pcs->Code == Code)
					{
						ShowProjectionProperties(static_cast<CoordinateSystem*>(pcs));
						return;
					}
				}
			}

			private void <missing_class_definition>::ShowProjectionProperties(CoordinateSystem *proj)
			{
				if (proj != nullptr)
				{
					frmProjectionProperties *form = new frmProjectionProperties(proj, m_database);
					form->tabControl1->SelectedIndex = m_propertiesTab;
					if (form->ShowDialog() == DialogResult::OK)
					{
						m_propertiesTab = form->tabControl1->SelectedIndex;
					}
					delete form;
				}
			}

			public void <missing_class_definition>::SelectNodeByCode(int code)
			{
				TreeNode *node = new TreeNode();
				this->Seek(this->Nodes, code, node->Nodes);

				MessageBox::Show(L"Found: " + std::to_wstring(node->Nodes->Count));
			}

			private void <missing_class_definition>::Seek(TreeNodeCollection *nodes, int code, TreeNodeCollection *results)
			{
				for (auto node : nodes)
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

			private void <missing_class_definition>::InitializeComponent()
			{
				this->SuspendLayout();
				this->ResumeLayout(false);

			}
		}
	}
}
