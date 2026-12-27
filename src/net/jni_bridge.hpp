#pragma once
#include <string>

void        openBrowserUrl(const std::string& url);
void        copyToClipboard(const std::string& text, const std::string& label);
std::string getClipboardText();
std::string urlEncode(const std::string& value);
std::string getDeviceCustomName();
bool        isVpnActive();
std::string getDeviceTimeZone();
std::string jniHttpGet(const std::string& url);
std::string base64DecodeStr(const std::string& in);
bool        jniAreNotificationsEnabled();
bool        jniActivityHasWindowFocus();
bool        jniRequestNotificationPermission(bool forceRetry = false);
void        jniShowNativeNotification(int notifId, const std::string& title, const std::string& body);
std::string getDeviceHWID();
