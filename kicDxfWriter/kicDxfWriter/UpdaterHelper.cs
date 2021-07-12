// --------------------------------------------------------------------------------------------------------------------
// <copyright file="UpdaterHelper.cs" company="MapWindow OSS Team - www.mapwindow.org">
//   MapWindow OSS Team - 2015
// </copyright>
// <summary>
//   Defines the UpdaterHelper type.
// </summary>
// --------------------------------------------------------------------------------------------------------------------

using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Reflection;
using System.Windows.Forms;
using Newtonsoft.Json;
//using MW5.Plugins.Concrete;

namespace kicDxfWriter
{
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

    public static class UpdaterHelper
    {
        private static bool _isx64;

        /// <summary>
        /// Downloads the latest version, if it exists.
        /// </summary>
        public static void GetLatestVersion()
        {
            AppConfig thisconfig = new AppConfig();
            var config = AppConfig.Instance;

            if (!config.UpdaterCheckNewVersion)
            {
                return;
            }

            // TODO: Add interval
            if (config.UpdaterLastChecked.Date.CompareTo(DateTime.Now.Date) == 0)
            {
                //  Logger.Current.Debug("Already checked today. Will check next time again.");
                config.UpdaterIsDownloading = false;
                return;
            }

            DownloadNewerVersion();
            config.UpdaterLastChecked = DateTime.Now;
            //   Logger.Current.Debug("New Last checked: " + config.UpdaterLastChecked);
        }

        /// <summary>
        /// Checks if a new version is available to download
        /// </summary>
        /// <param name="result">The result.</param>
        /// <param name="isx64">Is the current assembly x64.</param>
        /// <param name="type">The type, stable or beta</param>
        /// <param name="fileVersionInfo">The file version information.</param>
        /// <param name="downloadUrl">The download URL.</param>
        /// <param name="installerName">Name of the installer.</param>
        /// <returns>True when a new version is available</returns>
        private static bool CheckVersions(
            Rootobject result,
            bool isx64,
            string type,
            FileVersionInfo fileVersionInfo,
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
        /// Start method to download a possible newer version
        /// </summary>
        private static async void DownloadNewerVersion()
        {
            // Logger.Current.Debug("Checking for new version");
            var assembly = Assembly.GetExecutingAssembly();
            var fileVersionInfo = FileVersionInfo.GetVersionInfo(assembly.Location);
            //  Logger.Current.Debug("File version: {0}", fileVersionInfo.FileVersion);
            var processorArchitecture = assembly.GetName().ProcessorArchitecture;
            if (processorArchitecture == ProcessorArchitecture.Amd64 || processorArchitecture == ProcessorArchitecture.IA64)
            {
                _isx64 = true;
                //  Logger.Current.Debug("x64 version");
            }

            // Download json-file which will hold the version numbers and download url of the available versions.
          //  const string JsonLocation = @"http://www.isurvey.com.ng/kic-update.json";
            const string JsonLocation = @"https://www.dropbox.com/s/kmlnyafh6pansvh/kicUserData.JSon";
           // var result = JsonConvert.DeserializeObject<Rootobject>(File.ReadAllText(JsonLocation));

            var result = await DownloadHelper.DownloadSerializedJSONDataAsync<Rootobject>(File.ReadAllText(JsonLocation));
            if (result == null /*|| result == 0*/)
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

            MessageBox.Show("No new installers available");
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

