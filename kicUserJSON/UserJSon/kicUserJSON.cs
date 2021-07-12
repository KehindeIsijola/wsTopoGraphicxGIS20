using Newtonsoft.Json;
using System;
using System.IO;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Windows.Forms;
using System.Diagnostics;
using System.IO;
using System.Reflection;
using System.Net.Http;
using System.Net.Http.Headers;
using System.Threading.Tasks;

namespace UserJSon
{
    public class KicUserJSON
    {
        /*
       public struct InstallerInfo
        {
            public string Cpu { get; set; }

            public string Description { get; set; }

            public string DownloadUrl { get; set; }

            public string Name { get; set; }

            public Version Versionnumber { get; set; }

            public string RegisteredUser { get; set; }

            public string InstallDate { get; set; }

            public string Organisation { get; set; }

            public string ProductCode { get; set; }
        }
       public InstallerInfo InstallItems()
        {
            InstallerInfo instIf = new InstallerInfo();
            return instIf;
        }

        public InstallerInfo Items
        {

            get
            {
                return Items;
            }
            set
            {
                Items = value;
            }
        }
        */

        public KicUserJSON()
        {
        }

        internal class DllExportAttribute : Attribute
        {
            private string v;
            private CallingConvention stdCall;

            public DllExportAttribute(string v, CallingConvention stdCall)
            {
                this.v = v;
                this.stdCall = stdCall;
            }

        }
        private static bool _isx64;

        public static object AppConfig { get; private set; }

        public class Kicuser
        {
            public static string Versionnumber { get; private set; }
            public static string DownloadUrl { get; private set; }
            public static InstallerInfo installerInfo; //{get, private set }

            public class Rootobject
            {
                public Dictionary<string, User> Users { set; get; }
                public User User { get; set; }
            }

            public class User
            {
                public string ComputerName { get; set; }
                public string UserOrg { get; set; }
                public string SourceURL { get; set; }
                public string Package { get; set; }
                public string Version { get; set; }
                public string DateInstalled { get; set; }
                public string RegUser { get; set; }
                public string InstalledKey { get; set; }

                public static implicit operator Version(User v)
                {
                    throw new NotImplementedException();
                }
            }

            public void LoadJson(string fileName)// .json extension
            {
                // string json = r.ReadToEnd();
                //List<User> items = JsonConvert.DeserializeObject<List<User>>(json);
                var result = JsonConvert.DeserializeObject<Rootobject>(File.ReadAllText(fileName));
                foreach (var item in result.Users)
                {
                    String ik = item.Value.InstalledKey;
                }

                Version latestVersion;
                try
                {
                    latestVersion = result[key].Versionnumber;
                    downloadUrl = result[key].DownloadUrl;
                    installerName = result[key].Name;
                }
                catch /*(Exception ex)*/
                {
                    //  Logger.Current.Debug("Warning in CheckVersions: " + ex.Message);
                    downloadUrl = string.Empty;
                    installerName = string.Empty;
                    return false;
                }

                //  Logger.Current.Debug("Latest {0} version: {1}", type, latestVersion);
                if (latestVersion.Major >= fileVersionInfo.ProductMajorPart && latestVersion.Minor >= fileVersionInfo.ProductMinorPart
                    && latestVersion.Build >= fileVersionInfo.ProductBuildPart && latestVersion.Revision > fileVersionInfo.ProductPrivatePart)
                {
                    //  Logger.Current.Debug("New {0} version [{1}] available at {2}", type, latestVersion, downloadUrl);
                    return true;
                }

                return false;

            }

            private static bool CheckVersions(
                Rootobject result,
                bool isx64,
                string type,
                System.Diagnostics.FileVersionInfo fileVersionInfo,
                out string downloadUrl,
                out string installerName)
            {
                var key = isx64 ? type + "-x64" : type + "-x86";
                Version latestVersion;
                try
                {
                    latestVersion = new Version(result.User.Version);
                    downloadUrl = result.User.SourceURL;
                    installerName = result.User.RegUser;
                }
                catch /*(Exception ex)*/
                {
                    //  Logger.Current.Debug("Warning in CheckVersions: " + ex.Message);
                    downloadUrl = string.Empty;
                    installerName = string.Empty;
                    return false;
                }

                //  Logger.Current.Debug("Latest {0} version: {1}", type, latestVersion);
                if (latestVersion.Major >= fileVersionInfo.ProductMajorPart && latestVersion.Minor >= fileVersionInfo.ProductMinorPart
                    && latestVersion.Build >= fileVersionInfo.ProductBuildPart && latestVersion.Revision > fileVersionInfo.ProductPrivatePart)
                {
                    MessageBox.Show("New {0} version " + latestVersion.ToString() + "] available at " + downloadUrl, type);
                    return true;
                }

                return false;
            }

                /// <summary>
                /// Downloads the binary asynchronously.
                /// </summary>
                /// <param name="url">The URL.</param>
                /// <param name="filename">The filename.</param>
                /// <returns>The task</returns>
                public static async Task DownloadBinaryAsync(string url, string filename)
                {
                    //   Logger.Current.Trace("Start downloading new installer");
                    using (var client = new HttpClient())
                    {
                        using (var response = await client.GetAsync(url, HttpCompletionOption.ResponseHeadersRead))
                        {
                            using (var streamToReadFrom = await response.Content.ReadAsStreamAsync())
                            {
                                using (Stream streamToWriteTo = File.Open(filename, FileMode.Create))
                                {
                                    await streamToReadFrom.CopyToAsync(streamToWriteTo);
                                    //   Logger.Current.Info("New installer is downloaded and saved as " + filename);
                                }
                            }
                        }
                    }
                }

                /// <summary>
                /// Downloads the serialized json data asynchronous.
                /// </summary>
                /// <typeparam name="T">The type of output we expect our JSON data to be deserialized into</typeparam>
                /// <param name="url">The URL.</param>
                /// <remarks>http://www.constantinosorphanides.com/950/asynchronous-json-downloader-and-serializer-class-for-c-sharp/</remarks>
                /// <returns>The deserialized object</returns>
                public static async Task<T> DownloadSerializedJSONDataAsync<T>(string url) where T : new()
                {
                    using (var httpClient = new HttpClient())
                    {
                        httpClient.DefaultRequestHeaders.Accept.Add(new MediaTypeWithQualityHeaderValue("application/json"));
                        string jsonData;
                        try
                        {
                            jsonData = await httpClient.GetStringAsync(url);
                        }
                        catch /*(Exception ex)*/
                        {
                            //  Logger.Current.Debug("Exception in DownloadSerializedJSONDataAsync: " + ex.Message);
                            return default(T);
                        }

                        return !string.IsNullOrEmpty(jsonData) ? JsonConvert.DeserializeObject<T>(jsonData) : default(T);
                    }
                }
            }
       }
        /// <summary>
        /// Start method to download a possible newer version
        /// </summary>
        private static async void DownloadNewerVersion()
        {
            // Logger.Current.Debug("Checking for new version");
            var assembly = System.Reflection.Assembly.GetExecutingAssembly();
            var fileVersionInfo = System.Diagnostics.FileVersionInfo.GetVersionInfo(assembly.Location);
            //  Logger.Current.Debug("File version: {0}", fileVersionInfo.FileVersion);
            var processorArchitecture = assembly.GetName().ProcessorArchitecture;
            if (processorArchitecture == ProcessorArchitecture.Amd64 || processorArchitecture == ProcessorArchitecture.IA64)
            {
                _isx64 = true;
                //  Logger.Current.Debug("x64 version");
            }

            // Download json-file which will hold the version numbers and download url of the available versions.
            //  const string JsonLocation = @"http://www.isurvey.com.ng/kic-update.json";
            const string JsonLocation = @"https://www.dropbox.com/s/kmlnyafh6pansvh/setupDxfWriter.exe?dl=0";
            var result = await DownloadHelper.DownloadSerializedJSONDataAsync<Dictionary<string, InstallerInfo>>(JsonLocation);
            if (result == null || result.Count == 0)
            {
                // Logger.Current.Warn("Couldn't get mw5-update.json. Do you have a working Internet connection?");
                return;
            }

            string downloadUrl;// = result[downloadUrl].DownloadUrl.ToString();
            string installerName;

            // Check stable version:
            if (CheckVersions(result, _isx64, "Stable", fileVersionInfo, out downloadUrl, out installerName))
            {
                // Download installer
                var filename = Path.Combine(Path.GetTempPath(), installerName);
                AppConfig.Instance.UpdaterInstallername = filename;
                AppConfig.Instance.UpdaterIsDownloading = true;
                await DownloadHelper.DownloadBinaryAsync(downloadUrl, filename);
                AppConfig.Instance.UpdaterIsDownloading = false;
                // Set install flag
                AppConfig.Instance.UpdaterHasNewInstaller = true;

                // Got newest stable version, stop looking for beta installer;
                return;
            }

            // Check beta version:
            if (CheckVersions(result, _isx64, "Beta", fileVersionInfo, out downloadUrl, out installerName))
            {
                // Download installer
                var filename = Path.Combine(Path.GetTempPath(), installerName);
                AppConfig.Instance.UpdaterInstallername = filename;
                AppConfig.Instance.UpdaterIsDownloading = true;
                await DownloadHelper.DownloadBinaryAsync(downloadUrl, filename);
                AppConfig.Instance.UpdaterIsDownloading = false;

                // Set install flag
                AppConfig.Instance.UpdaterHasNewInstaller = true;
                return;
            }


        //  Logger.Current.Debug("No new installers available");
    }


    /// <summary>
    /// Structure to deserialize the json file
    /// </summary>
        public struct InstallerInfo
        {
            public string Cpu { get; set; }

            public string Description { get; set; }

            public string DownloadUrl { get; set; }

            public string Name { get; set; }

            public Version Versionnumber { get; set; }

            public string RegisteredUser { get; set; }

            public string InstallDate { get; set; }

            public string Organisation { get; set; }

            public string ProductCode { get; set; }
        }


    }
}