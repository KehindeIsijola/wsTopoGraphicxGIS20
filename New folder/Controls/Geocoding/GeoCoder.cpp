#include "GeoCoder.h"
#include "Point2D.h"
#include "Placemark.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Geocoding
		{
std::wstring GeoCoder::LanguageStr = L"en";
std::wstring GeoCoder::Server = L"google.com";
std::wstring GeoCoder::UserAgent = L"Mozilla/5.0 (Windows; U; Windows NT 6.0; en-US; rv:1.9.1.7) Gecko/20091221 Firefox/3.5.7";
std::wstring GeoCoder::APIKey = LR"(ABQIAAAAWaQgWiEBF3lW97ifKnAczhRAzBk5Igf8Z5n2W3hNnMT0j2TikxTLtVIGU7hCLLHMAuAMt-BO5UrEWA)";
const std::wstring GeoCoder::requestAccept = L"*/*";
int GeoCoder::TimeoutMs = 22 * 1000;

			GeoCoderStatusCode GeoCoder::GetPoints(const std::wstring &keywords, std::vector<Point2D*> &pointList)
			{
				return GetLatLngFromGeocoderUrl(MakeGeocoderUrl(keywords, LanguageStr), pointList);
			}

			Point2D *GeoCoder::GetPoint(const std::wstring &keywords, GeoCoderStatusCode &status)
			{
				std::vector<Point2D*> pointList;
				status = GetPoints(keywords, pointList);
				return pointList.size() > 0 && pointList.size() > 0 ? pointList[0] : nullptr;
			}

			GeoCoderStatusCode GeoCoder::GetPlacemarks(Point2D *location, std::vector<Placemark*> &placemarkList)
			{
				return GetPlacemarkFromReverseGeocoderUrl(MakeReverseGeocoderUrl(location, LanguageStr), placemarkList);
			}

			Placemark *GeoCoder::GetPlacemark(Point2D *location, GeoCoderStatusCode &status)
			{
				std::vector<Placemark*> pointList;
				status = GetPlacemarks(location, pointList);
				return pointList.size() > 0 && pointList.size() > 0 ? pointList[0] : nullptr;
			}

const std::wstring GeoCoder::ReverseGeocoderUrlFormat = L"http://maps.{4}/maps/geo?hl={0}&ll={1},{2}&output=xml&key={3}";
const std::wstring GeoCoder::GeocoderUrlFormat = L"http://maps.{3}/maps/geo?q={0}&hl={1}&output=kml&key={2}";

			std::wstring GeoCoder::MakeGeocoderUrl(const std::wstring &keywords, const std::wstring &language)
			{
				return std::wstring::Format(GeocoderUrlFormat, StringHelper::replace(keywords, L' ', L'+'), language, APIKey, Server);
			}

			std::wstring GeoCoder::MakeReverseGeocoderUrl(Point2D *pt, const std::wstring &language)
			{
				return std::wstring::Format(CultureInfo::InvariantCulture, ReverseGeocoderUrlFormat, language, pt->getLat(), pt->getLng(), APIKey, Server);
			}

			GeoCoderStatusCode GeoCoder::GetLatLngFromGeocoderUrl(const std::wstring &url, std::vector<Point2D*> &pointList)
			{
				auto status = GeoCoderStatusCode::Unknow;
				pointList.clear();

				try
				{
				std::wstring urlEnd = url.substr((int)url.find(L"geo?q="));

				std::wstring geo = GetContentUsingHttp(url);

					if (!geo.empty())
					{
					if (StringHelper::startsWith(geo, L"200"))
					{
						// true : 200,4,56.1451640,22.0681787
						// false: 602,0,0,0
						std::vector<std::wstring> values = StringHelper::split(geo, L',');
						if (values.size() == 4)
						{
							status = static_cast<GeoCoderStatusCode>(std::stoi(values[0]));
							if (status == GeoCoderStatusCode::G_GEO_SUCCESS)
							{
							double lat = std::stod(values[2], CultureInfo::InvariantCulture);
							double lng = std::stod(values[3], CultureInfo::InvariantCulture);

							pointList = std::vector<Point2D*>();
							Point2D tempVar(lat, lng);
							pointList.push_back(&tempVar);
							}
						}
					}
					else if (StringHelper::startsWith(geo, L"<?xml"))
					{
					//					#region -- kml response --
						//<?xml version="1.0" encoding="UTF-8" ?>
						//<kml xmlns="http://earth.google.com/kml/2.0">
						//<Response>
						//  <name>Lithuania, Vilnius</name>
						//  <Status>
						//    <code>200</code>
						//    <request>geocode</request>
						//  </Status>
						//  <Placemark id="p1">
						//    <address>Vilnius, Lithuania</address>
						//    <AddressDetails Accuracy="4" xmlns="urn:oasis:names:tc:ciq:xsdschema:xAL:2.0">
						//      <Country>
						//      <CountryNameCode>LT</CountryNameCode>
						//      <CountryName>Lithuania</CountryName>

						//      <SubAdministrativeArea>
						//         <SubAdministrativeAreaName>Vilnius Region</SubAdministrativeAreaName>
						//         <Locality>
						//            <LocalityName>Vilnius</LocalityName>
						//         </Locality>
						//     </SubAdministrativeArea>

						//     </Country>
						//     </AddressDetails>
						//    <ExtendedData>
						//      <LatLonBox north="54.8616279" south="54.4663633" east="25.4839269" west="24.9688846" />
						//    </ExtendedData>
						//    <Point><coordinates>25.2800243,54.6893865,0</coordinates></Point>
						//  </Placemark>
						//</Response>
						//</kml> 
					//					#endregion

						XmlDocument *doc = new XmlDocument();
						doc->LoadXml(geo);

						XmlNamespaceManager *nsMgr = new XmlNamespaceManager(doc->NameTable);
						nsMgr->AddNamespace(L"sm", StringHelper::formatSimple(L"http://earth.{0}/kml/2.0", Server));
						nsMgr->AddNamespace(L"sn", L"urn:oasis:names:tc:ciq:xsdschema:xAL:2.0");

						XmlNode *nn = doc->SelectSingleNode(L"//sm:Status/sm:code", nsMgr);
						if (nn != nullptr)
						{
							status = static_cast<GeoCoderStatusCode>(std::stoi(nn->InnerText));
							if (status == GeoCoderStatusCode::G_GEO_SUCCESS)
							{
							pointList = std::vector<Point2D*>();

							XmlNodeList *l = doc->SelectNodes(L"/sm:kml/sm:Response/sm:Placemark", nsMgr);
							if (l != nullptr)
							{
								for (auto n : l)
								{
									nn = n->SelectSingleNode(L"sm:Point/sm:coordinates", nsMgr);
									if (nn != nullptr)
									{
										std::vector<std::wstring> values = nn->InnerText->Split(L',');
										if (values.size() >= 2)
										{
										double lat = std::stod(values[1], CultureInfo::InvariantCulture);
										double lng = std::stod(values[0], CultureInfo::InvariantCulture);

										Point2D tempVar2(lat, lng);
										pointList.push_back(&tempVar2);
										}
									}
								}
							}
							}
						}
					}
					}
				}
				catch (const std::runtime_error &ex)
				{
				Debug::WriteLine(L"GetLatLngFromGeocoderUrl: " + ex);
				}

				return status;
			}

			GeoCoderStatusCode GeoCoder::GetPlacemarkFromReverseGeocoderUrl(const std::wstring &url, std::vector<Placemark*> &placemarkList)
			{
				GeoCoderStatusCode status = GeoCoderStatusCode::Unknow;
				placemarkList.clear();

				try
				{
					std::wstring urlEnd = url.substr((int)url.find(L"geo?hl="));

					std::wstring reverse = reverse = GetContentUsingHttp(url);

					if (!reverse.empty())
					{
						if (StringHelper::startsWith(reverse, L"200"))
						{
							std::wstring acc = reverse.substr(0, (int)reverse.find(L'\"'));
							auto ret = new Placemark(reverse.substr((int)reverse.find(L'\"')));
							ret->Accuracy = std::stoi(dynamic_cast<std::wstring>(StringHelper::split(acc, L',').GetValue(1)));
							placemarkList = std::vector<Placemark*>();
							placemarkList.push_back(ret);
							status = GeoCoderStatusCode::G_GEO_SUCCESS;
						}
						else if (StringHelper::startsWith(reverse, L"<?xml"))
						{
					//						 #region -- kml version --
							//<?xml version="1.0" encoding="UTF-8" ?>
							//<kml xmlns="http://earth.server.com/kml/2.0">
							// <Response>
							//  <name>55.023322,24.668408</name>
							//  <Status>
							//    <code>200</code>
							//    <request>geocode</request>
							//  </Status>

							//  <Placemark id="p1">
							//    <address>4313, Širvintos 19023, Lithuania</address>
							//    <AddressDetails Accuracy="6" xmlns="urn:oasis:names:tc:ciq:xsdschema:xAL:2.0"><Country><CountryNameCode>LT</CountryNameCode><CountryName>Lithuania</CountryName><SubAdministrativeArea><SubAdministrativeAreaName>Vilnius Region</SubAdministrativeAreaName><Locality><LocalityName>Širvintos</LocalityName><Thoroughfare><ThoroughfareName>4313</ThoroughfareName></Thoroughfare><PostalCode><PostalCodeNumber>19023</PostalCodeNumber></PostalCode></Locality></SubAdministrativeArea></Country></AddressDetails>
							//    <ExtendedData>
							//      <LatLonBox north="55.0270661" south="55.0207709" east="24.6711965" west="24.6573382" />
							//    </ExtendedData>
							//    <Point><coordinates>24.6642677,55.0239187,0</coordinates></Point>
							//  </Placemark>

							//  <Placemark id="p2">
							//    <address>Širvintos 19023, Lithuania</address>
							//    <AddressDetails Accuracy="5" xmlns="urn:oasis:names:tc:ciq:xsdschema:xAL:2.0"><Country><CountryNameCode>LT</CountryNameCode><CountryName>Lithuania</CountryName><SubAdministrativeArea><SubAdministrativeAreaName>Vilnius Region</SubAdministrativeAreaName><Locality><LocalityName>Širvintos</LocalityName><PostalCode><PostalCodeNumber>19023</PostalCodeNumber></PostalCode></Locality></SubAdministrativeArea></Country></AddressDetails>
							//    <ExtendedData>
							//      <LatLonBox north="55.1109513" south="54.9867479" east="24.7563286" west="24.5854650" />
							//    </ExtendedData>
							//    <Point><coordinates>24.6778290,55.0561428,0</coordinates></Point>
							//  </Placemark>

							//  <Placemark id="p3">
							//    <address>Širvintos, Lithuania</address>
							//    <AddressDetails Accuracy="4" xmlns="urn:oasis:names:tc:ciq:xsdschema:xAL:2.0"><Country><CountryNameCode>LT</CountryNameCode><CountryName>Lithuania</CountryName><SubAdministrativeArea><SubAdministrativeAreaName>Vilnius Region</SubAdministrativeAreaName><Locality><LocalityName>Širvintos</LocalityName></Locality></SubAdministrativeArea></Country></AddressDetails>
							//    <ExtendedData>
							//      <LatLonBox north="55.1597127" south="54.8595715" east="25.2358124" west="24.5536348" />
							//    </ExtendedData>
							//    <Point><coordinates>24.9447696,55.0482439,0</coordinates></Point>
							//  </Placemark>

							//  <Placemark id="p4">
							//    <address>Vilnius Region, Lithuania</address>
							//    <AddressDetails Accuracy="3" xmlns="urn:oasis:names:tc:ciq:xsdschema:xAL:2.0"><Country><CountryNameCode>LT</CountryNameCode><CountryName>Lithuania</CountryName><SubAdministrativeArea><SubAdministrativeAreaName>Vilnius Region</SubAdministrativeAreaName></SubAdministrativeArea></Country></AddressDetails>
							//    <ExtendedData>
							//      <LatLonBox north="55.5177330" south="54.1276791" east="26.7590747" west="24.3866334" />
							//    </ExtendedData>
							//    <Point><coordinates>25.2182138,54.8086502,0</coordinates></Point>
							//  </Placemark>

							//  <Placemark id="p5">
							//    <address>Lithuania</address>
							//    <AddressDetails Accuracy="1" xmlns="urn:oasis:names:tc:ciq:xsdschema:xAL:2.0"><Country><CountryNameCode>LT</CountryNameCode><CountryName>Lithuania</CountryName></Country></AddressDetails>
							//    <ExtendedData>
							//      <LatLonBox north="56.4503174" south="53.8986720" east="26.8356500" west="20.9310000" />
							//    </ExtendedData>
							//    <Point><coordinates>23.8812750,55.1694380,0</coordinates></Point>
							//  </Placemark>
							//</Response>
							//</kml> 
					//						#endregion

					//						#region KML
							XmlDocument *doc = new XmlDocument();
							doc->LoadXml(reverse);

							XmlNamespaceManager *nsMgr = new XmlNamespaceManager(doc->NameTable);
							nsMgr->AddNamespace(L"sm", StringHelper::formatSimple(L"http://earth.{0}/kml/2.0", Server));
							nsMgr->AddNamespace(L"sn", L"urn:oasis:names:tc:ciq:xsdschema:xAL:2.0");

							auto codeNode = doc->SelectSingleNode(L"//sm:Status/sm:code", nsMgr);
							if (codeNode != nullptr)
							{
								status = static_cast<GeoCoderStatusCode>(std::stoi(codeNode->InnerText));
								if (status == GeoCoderStatusCode::G_GEO_SUCCESS)
								{
									placemarkList = std::vector<Placemark*>();
									XmlNodeList *l = doc->SelectNodes(L"/sm:kml/sm:Response/sm:Placemark", nsMgr);
									if (l != nullptr)
									{
										for (auto n : l)
										{
											XmlNode *nnd, *nnl, *nn;
											{
												nn = n->SelectSingleNode(L"sm:address", nsMgr);
												if (nn != nullptr)
												{
													auto ret = new Placemark(nn->InnerText);

													nnd = n->SelectSingleNode(L"sn:AddressDetails", nsMgr);
													if (nnd != nullptr)
													{
														nn = nnd->SelectSingleNode(L"@Accuracy", nsMgr);
														if (nn != nullptr)
														{
															ret->Accuracy = std::stoi(nn->InnerText);
														}

														nn = nnd->SelectSingleNode(L"sn:Country/sn:CountryNameCode", nsMgr);
														if (nn != nullptr)
														{
															ret->CountryNameCode = nn->InnerText;
														}

														nn = nnd->SelectSingleNode(L"sn:Country/sn:CountryName", nsMgr);
														if (nn != nullptr)
														{
															ret->CountryName = nn->InnerText;
														}

														nn = nnd->SelectSingleNode(L"descendant::sn:AdministrativeArea/sn:AdministrativeAreaName", nsMgr);
														if (nn != nullptr)
														{
															ret->AdministrativeAreaName = nn->InnerText;
														}

														nn = nnd->SelectSingleNode(L"descendant::sn:SubAdministrativeArea/sn:SubAdministrativeAreaName", nsMgr);
														if (nn != nullptr)
														{
															ret->SubAdministrativeAreaName = nn->InnerText;
														}

														// Locality or DependentLocality tag ?
														nnl = (nnd->SelectSingleNode(L"descendant::sn:Locality", nsMgr) != nullptr) ? nnd->SelectSingleNode(L"descendant::sn:Locality", nsMgr) : nnd->SelectSingleNode(L"descendant::sn:DependentLocality", nsMgr);
														if (nnl != nullptr)
														{
															nn = nnl->SelectSingleNode(StringHelper::formatSimple(L"sn:{0}Name", nnl->Name), nsMgr);
															if (nn != nullptr)
															{
																ret->LocalityName = nn->InnerText;
															}

															nn = nnl->SelectSingleNode(L"sn:Thoroughfare/sn:ThoroughfareName", nsMgr);
															if (nn != nullptr)
															{
																ret->ThoroughfareName = nn->InnerText;
															}

															nn = nnl->SelectSingleNode(L"sn:PostalCode/sn:PostalCodeNumber", nsMgr);
															if (nn != nullptr)
															{
																ret->PostalCodeNumber = nn->InnerText;
															}
														}
													}
													placemarkList.push_back(ret);
												}
											}
										}
									}
								}
							}
					//						#endregion
						}
					}
				}
				catch (const std::runtime_error &ex)
				{
					placemarkList.clear();
					Debug::WriteLine(L"GetPlacemarkReverseGeocoderUrl: " + ex.what());
				}

				return status;
			}

			std::wstring GeoCoder::GetContentUsingHttp(const std::wstring &url)
			{
				std::wstring ret = L"";

				HttpWebRequest *request = static_cast<HttpWebRequest*>(WebRequest::Create(url));
				//if (WebProxy != null)
				//{
				//    request.Proxy = WebProxy;
				//}

				request->UserAgent = UserAgent;
				request->Timeout = TimeoutMs;
				request->ReadWriteTimeout = TimeoutMs * 6;
				request->Accept = requestAccept;
				//request.Referer = RefererUrl;

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (HttpWebResponse response = dynamic_cast<HttpWebResponse^>(request.GetResponse()))
				{
					HttpWebResponse *response = dynamic_cast<HttpWebResponse*>(request->GetResponse());
					if (response->StatusCode == HttpStatusCode::OK)
					{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (Stream responseStream = response.GetResponseStream())
						{
							Stream *responseStream = response->GetResponseStream();
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (StreamReader read = new StreamReader(responseStream, Encoding.UTF8))
							{
								StreamReader *read = new StreamReader(responseStream, Encoding::UTF8);
								ret = read->ReadToEnd();
								delete read;
							}
						}
					}
					response->Close();
				}

				return ret;
			}
		}
	}
}
