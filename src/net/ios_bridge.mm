#import "jni_bridge.hpp"
#import "../ios_compat.hpp"
#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <UserNotifications/UserNotifications.h>
#import <CommonCrypto/CommonDigest.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <sys/utsname.h>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <vector>
#include <mutex>

static id<MTLDevice> g_rroMetalDevice = nil;
static NSMutableArray<id<MTLTexture>>* g_rroRetainedTextures = nil;
static std::mutex g_texMutex;

void RRO_SetMetalDevice(void* devicePtr) {
    g_rroMetalDevice = (__bridge id<MTLDevice>)devicePtr;
}

void* RRO_CreateMetalTextureFromRGBA(const unsigned char* rgba, int width, int height) {
    if (!rgba || width <= 0 || height <= 0) return nullptr;
    if (!g_rroMetalDevice) {
        g_rroMetalDevice = MTLCreateSystemDefaultDevice();
    }
    if (!g_rroMetalDevice) return nullptr;

    MTLTextureDescriptor* desc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                    width:(NSUInteger)width
                                                                                   height:(NSUInteger)height
                                                                                mipmapped:NO];
    desc.usage = MTLTextureUsageShaderRead;
    id<MTLTexture> tex = [g_rroMetalDevice newTextureWithDescriptor:desc];
    if (!tex) return nullptr;

    MTLRegion region = MTLRegionMake2D(0, 0, (NSUInteger)width, (NSUInteger)height);
    [tex replaceRegion:region mipmapLevel:0 withBytes:rgba bytesPerRow:(NSUInteger)(width * 4)];

    std::lock_guard<std::mutex> lk(g_texMutex);
    if (!g_rroRetainedTextures) {
        g_rroRetainedTextures = [NSMutableArray new];
    }
    [g_rroRetainedTextures addObject:tex];
    return (__bridge void*)tex;
}

void RRO_DestroyMetalTexture(void* texPtr) {
    if (!texPtr) return;
    id<MTLTexture> tex = (__bridge id<MTLTexture>)texPtr;
    std::lock_guard<std::mutex> lk(g_texMutex);
    if (g_rroRetainedTextures && tex) {
        [g_rroRetainedTextures removeObject:tex];
    }
}

const char* RRO_GetDocumentsDir() {
    static std::string s_doc;
    static std::once_flag once;
    std::call_once(once, []() {
        NSArray<NSString*>* dirs = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
        NSString* p = dirs.count ? dirs[0] : NSTemporaryDirectory();
        s_doc = p ? p.UTF8String : "/tmp";
    });
    return s_doc.c_str();
}

const char* RRO_GetCacheDir() {
    static std::string s_cache;
    static std::once_flag once;
    std::call_once(once, []() {
        NSArray<NSString*>* dirs = NSSearchPathForDirectoriesInDomains(NSCachesDirectory, NSUserDomainMask, YES);
        NSString* p = dirs.count ? dirs[0] : NSTemporaryDirectory();
        s_cache = p ? p.UTF8String : "/tmp";
    });
    return s_cache.c_str();
}

const char* RRO_GetBundlePath() {
    static std::string s_bnd;
    static std::once_flag once;
    std::call_once(once, []() {
        NSString* p = [[NSBundle mainBundle] bundlePath];
        s_bnd = p ? p.UTF8String : "";
    });
    return s_bnd.c_str();
}

void openBrowserUrl(const std::string& url) {
    if (url.empty()) return;
    NSString* nsUrl = [NSString stringWithUTF8String:url.c_str()];
    if (!nsUrl) return;
    NSURL* u = [NSURL URLWithString:nsUrl];
    if (!u) return;
    dispatch_async(dispatch_get_main_queue(), ^{
        [[UIApplication sharedApplication] openURL:u options:@{} completionHandler:nil];
    });
}

void copyToClipboard(const std::string& text, const std::string& label) {
    (void)label;
    NSString* ns = [NSString stringWithUTF8String:text.c_str()];
    if (!ns) return;
    if ([NSThread isMainThread]) {
        UIPasteboard.generalPasteboard.string = ns;
    } else {
        dispatch_async(dispatch_get_main_queue(), ^{
            UIPasteboard.generalPasteboard.string = ns;
        });
    }
}

std::string getClipboardText() {
    __block std::string out;
    if ([NSThread isMainThread]) {
        NSString* s = UIPasteboard.generalPasteboard.string;
        if (s) out = s.UTF8String;
    } else {
        dispatch_sync(dispatch_get_main_queue(), ^{
            NSString* s = UIPasteboard.generalPasteboard.string;
            if (s) out = s.UTF8String;
        });
    }
    return out;
}

std::string urlEncode(const std::string& value) {
    std::string escaped;
    escaped.reserve(value.size() + 16);
    char hex[4];
    for (unsigned char c : value) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            escaped += static_cast<char>(c);
        } else {
            snprintf(hex, sizeof(hex), "%%%02X", static_cast<unsigned int>(c));
            escaped += hex;
        }
    }
    return escaped;
}

std::string getDeviceCustomName() {
    NSString* devName = UIDevice.currentDevice.name;
    if (devName && devName.length > 0) {
        return devName.UTF8String;
    }
    struct utsname u{};
    if (uname(&u) == 0 && u.machine[0]) {
        return std::string(u.machine);
    }
    return "iPhone";
}

bool isVpnActive() {
    struct ifaddrs* interfaces = nullptr;
    if (getifaddrs(&interfaces) != 0 || !interfaces) return false;
    bool active = false;
    for (struct ifaddrs* ifa = interfaces; ifa != nullptr; ifa = ifa->ifa_next) {
        if (!ifa->ifa_name) continue;
        if (!(ifa->ifa_flags & IFF_UP)) continue;
        const char* n = ifa->ifa_name;
        if (strncmp(n, "utun", 4) == 0 || strncmp(n, "ppp", 3) == 0 || strncmp(n, "ipsec", 5) == 0) {
            if (ifa->ifa_addr && (ifa->ifa_addr->sa_family == AF_INET || ifa->ifa_addr->sa_family == AF_INET6)) {
                active = true;
                break;
            }
        }
    }
    freeifaddrs(interfaces);
    return active;
}

std::string getDeviceTimeZone() {
    NSTimeZone* tz = [NSTimeZone localTimeZone];
    if (tz && tz.name) return tz.name.UTF8String;
    return "UTC";
}

std::string jniHttpGet(const std::string& url) {
    if (url.empty()) return "";
    NSString* nsUrl = [NSString stringWithUTF8String:url.c_str()];
    NSURL* u = nsUrl ? [NSURL URLWithString:nsUrl] : nil;
    if (!u) return "";

    NSMutableURLRequest* req = [NSMutableURLRequest requestWithURL:u
                                                       cachePolicy:NSURLRequestReloadIgnoringLocalCacheData
                                                   timeoutInterval:12.0];
    [req setValue:@"ElementRRO-iOS/1.0" forHTTPHeaderField:@"User-Agent"];

    __block std::string result;
    dispatch_semaphore_t sem = dispatch_semaphore_create(0);
    NSURLSessionDataTask* task = [[NSURLSession sharedSession] dataTaskWithRequest:req
                                                               completionHandler:^(NSData* data, NSURLResponse* resp, NSError* err) {
        (void)resp;
        if (!err && data && data.length > 0) {
            result.assign(static_cast<const char*>(data.bytes), data.length);
        }
        dispatch_semaphore_signal(sem);
    }];
    [task resume];
    dispatch_semaphore_wait(sem, dispatch_time(DISPATCH_TIME_NOW, (int64_t)(13 * NSEC_PER_SEC)));
    return result;
}

bool RRO_HttpGetBytes(const std::string& url, std::vector<uint8_t>& outRaw, int& outHttpCode) {
    outRaw.clear();
    outHttpCode = 0;
    if (url.empty()) return false;
    NSString* nsUrl = [NSString stringWithUTF8String:url.c_str()];
    NSURL* u = nsUrl ? [NSURL URLWithString:nsUrl] : nil;
    if (!u) return false;

    NSMutableURLRequest* req = [NSMutableURLRequest requestWithURL:u
                                                       cachePolicy:NSURLRequestReloadIgnoringLocalCacheData
                                                   timeoutInterval:20.0];
    [req setValue:@"ElementRRO-iOS/1.0" forHTTPHeaderField:@"User-Agent"];

    __block bool ok = false;
    __block int code = 0;
    dispatch_semaphore_t sem = dispatch_semaphore_create(0);
    NSURLSessionDataTask* task = [[NSURLSession sharedSession] dataTaskWithRequest:req
                                                               completionHandler:^(NSData* data, NSURLResponse* resp, NSError* err) {
        if ([resp isKindOfClass:[NSHTTPURLResponse class]]) {
            code = (int)[(NSHTTPURLResponse*)resp statusCode];
        }
        if (!err && data && data.length > 0 && code >= 200 && code < 300) {
            const uint8_t* bytes = static_cast<const uint8_t*>(data.bytes);
            outRaw.assign(bytes, bytes + data.length);
            ok = true;
        }
        dispatch_semaphore_signal(sem);
    }];
    [task resume];
    dispatch_semaphore_wait(sem, dispatch_time(DISPATCH_TIME_NOW, (int64_t)(21 * NSEC_PER_SEC)));
    outHttpCode = code;
    return ok;
}

bool RRO_HttpPostJson(const std::string& url, const std::string& xAuthTicket, const std::string& jsonBody, int& outHttpCode, std::string& outResp) {
    outHttpCode = 0;
    outResp.clear();
    if (url.empty()) return false;
    NSString* nsUrl = [NSString stringWithUTF8String:url.c_str()];
    NSURL* u = nsUrl ? [NSURL URLWithString:nsUrl] : nil;
    if (!u) return false;

    NSMutableURLRequest* req = [NSMutableURLRequest requestWithURL:u
                                                       cachePolicy:NSURLRequestReloadIgnoringLocalCacheData
                                                   timeoutInterval:15.0];
    req.HTTPMethod = @"POST";
    [req setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
    if (!xAuthTicket.empty()) {
        NSString* t = [NSString stringWithUTF8String:xAuthTicket.c_str()];
        if (t) [req setValue:t forHTTPHeaderField:@"X-Authorization"];
    }
    if (!jsonBody.empty()) {
        req.HTTPBody = [NSData dataWithBytes:jsonBody.data() length:jsonBody.size()];
    }

    __block bool ok = false;
    __block int code = 0;
    dispatch_semaphore_t sem = dispatch_semaphore_create(0);
    NSURLSessionDataTask* task = [[NSURLSession sharedSession] dataTaskWithRequest:req
                                                               completionHandler:^(NSData* data, NSURLResponse* resp, NSError* err) {
        if ([resp isKindOfClass:[NSHTTPURLResponse class]]) {
            code = (int)[(NSHTTPURLResponse*)resp statusCode];
        }
        if (data && data.length > 0) {
            outResp.assign(static_cast<const char*>(data.bytes), data.length);
        }
        if (!err && code >= 200 && code < 300) ok = true;
        dispatch_semaphore_signal(sem);
    }];
    [task resume];
    dispatch_semaphore_wait(sem, dispatch_time(DISPATCH_TIME_NOW, (int64_t)(16 * NSEC_PER_SEC)));
    outHttpCode = code;
    return ok;
}

std::string base64DecodeStr(const std::string& in) {
    if (in.empty()) return "";
    NSString* ns = [NSString stringWithUTF8String:in.c_str()];
    if (!ns) return "";
    NSData* d = [[NSData alloc] initWithBase64EncodedString:ns options:NSDataBase64DecodingIgnoreUnknownCharacters];
    if (!d || d.length == 0) return "";
    return std::string(static_cast<const char*>(d.bytes), d.length);
}

bool jniAreNotificationsEnabled() {
    __block BOOL enabled = YES;
    dispatch_semaphore_t sem = dispatch_semaphore_create(0);
    [[UNUserNotificationCenter currentNotificationCenter] getNotificationSettingsWithCompletionHandler:^(UNNotificationSettings* settings) {
        enabled = (settings.authorizationStatus == UNAuthorizationStatusAuthorized ||
                   settings.authorizationStatus == UNAuthorizationStatusProvisional);
        dispatch_semaphore_signal(sem);
    }];
    dispatch_semaphore_wait(sem, dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1 * NSEC_PER_SEC)));
    return enabled ? true : false;
}

bool jniActivityHasWindowFocus() {
    __block bool active = true;
    if ([NSThread isMainThread]) {
        active = (UIApplication.sharedApplication.applicationState == UIApplicationStateActive);
    } else {
        dispatch_sync(dispatch_get_main_queue(), ^{
            active = (UIApplication.sharedApplication.applicationState == UIApplicationStateActive);
        });
    }
    return active;
}

bool jniRequestNotificationPermission(bool forceRetry) {
    (void)forceRetry;
    static std::once_flag once;
    std::call_once(once, []() {
        [[UNUserNotificationCenter currentNotificationCenter]
            requestAuthorizationWithOptions:(UNAuthorizationOptionAlert | UNAuthorizationOptionSound | UNAuthorizationOptionBadge)
                          completionHandler:^(BOOL granted, NSError* error) { (void)granted; (void)error; }];
    });
    return true;
}

void jniShowNativeNotification(int notifId, const std::string& title, const std::string& body) {
    UNMutableNotificationContent* content = [[UNMutableNotificationContent alloc] init];
    content.title = [NSString stringWithUTF8String:title.c_str()] ?: @"ElementRRO";
    content.body  = [NSString stringWithUTF8String:body.c_str()] ?: @"";
    content.sound = [UNNotificationSound defaultSound];

    NSString* ident = [NSString stringWithFormat:@"rro_notif_%d", notifId];
    UNNotificationRequest* req = [UNNotificationRequest requestWithIdentifier:ident content:content trigger:nil];
    [[UNUserNotificationCenter currentNotificationCenter] addNotificationRequest:req withCompletionHandler:nil];
}

std::string getDeviceHWID() {
    static std::string cachedHwid;
    static std::mutex mu;
    std::lock_guard<std::mutex> lk(mu);
    if (!cachedHwid.empty()) return cachedHwid;

    NSUserDefaults* defs = NSUserDefaults.standardUserDefaults;
    NSString* stored = [defs stringForKey:@"com.element.rro.hwid.v1"];
    if (stored && stored.length >= 16) {
        cachedHwid = stored.UTF8String;
        return cachedHwid;
    }

    NSString* idfv = UIDevice.currentDevice.identifierForVendor.UUIDString;
    if (!idfv || idfv.length == 0) {
        idfv = [[NSUUID UUID] UUIDString];
    }
    NSData* data = [idfv dataUsingEncoding:NSUTF8StringEncoding];
    unsigned char digest[CC_SHA256_DIGEST_LENGTH];
    CC_SHA256(data.bytes, (CC_LONG)data.length, digest);
    char hex[CC_SHA256_DIGEST_LENGTH * 2 + 1];
    for (int i = 0; i < CC_SHA256_DIGEST_LENGTH; ++i) {
        snprintf(hex + i * 2, 3, "%02x", digest[i]);
    }
    hex[CC_SHA256_DIGEST_LENGTH * 2] = 0;
    cachedHwid = std::string(hex, 32);
    [defs setObject:[NSString stringWithUTF8String:cachedHwid.c_str()] forKey:@"com.element.rro.hwid.v1"];
    [defs synchronize];
    return cachedHwid;
}
