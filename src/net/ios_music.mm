#import "../ios_compat.hpp"
#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import <WebKit/WebKit.h>
#include <atomic>
#include <mutex>
#include <string>
#include <vector>

static void ensureAudioSession() {
    static std::once_flag once;
    std::call_once(once, []() {
        AVAudioSession* sess = [AVAudioSession sharedInstance];
        [sess setCategory:AVAudioSessionCategoryPlayback
              withOptions:AVAudioSessionCategoryOptionMixWithOthers
                    error:nil];
        [sess setActive:YES error:nil];
    });
}

static UIViewController* topMostVC() {
    UIWindow* keyWin = nil;
    if (@available(iOS 13.0, *)) {
        for (UIScene* sc in UIApplication.sharedApplication.connectedScenes) {
            if (sc.activationState == UISceneActivationStateForegroundActive &&
                [sc isKindOfClass:UIWindowScene.class]) {
                for (UIWindow* w in ((UIWindowScene*)sc).windows) {
                    if (w.isKeyWindow) { keyWin = w; break; }
                }
                if (!keyWin && ((UIWindowScene*)sc).windows.count > 0) {
                    keyWin = ((UIWindowScene*)sc).windows.firstObject;
                }
            }
        }
    }
    UIViewController* vc = keyWin.rootViewController;
    while (vc.presentedViewController) {
        vc = vc.presentedViewController;
    }
    return vc;
}

// ---------- Generic HTTP for Yandex Music ----------
bool RRO_HttpRequest(const std::string& url, const std::string& method,
                     const std::vector<std::pair<std::string, std::string>>& headers,
                     const std::string& body, int& outHttpCode, std::string& outResp) {
    outHttpCode = 0;
    outResp.clear();
    if (url.empty()) return false;
    NSString* nsUrl = [NSString stringWithUTF8String:url.c_str()];
    NSURL* u = nsUrl ? [NSURL URLWithString:nsUrl] : nil;
    if (!u) return false;

    NSMutableURLRequest* req = [NSMutableURLRequest requestWithURL:u
                                                       cachePolicy:NSURLRequestReloadIgnoringLocalCacheData
                                                   timeoutInterval:15.0];
    req.HTTPMethod = [NSString stringWithUTF8String:(method.empty() ? "GET" : method.c_str())] ?: @"GET";
    for (const auto& kv : headers) {
        NSString* k = [NSString stringWithUTF8String:kv.first.c_str()];
        NSString* v = [NSString stringWithUTF8String:kv.second.c_str()];
        if (k && v) [req setValue:v forHTTPHeaderField:k];
    }
    if (!body.empty()) {
        req.HTTPBody = [NSData dataWithBytes:body.data() length:body.size()];
    }

    __block int code = 0;
    __block bool ok = false;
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

bool RRO_HttpDownloadToFile(const std::string& url, const std::string& destPath) {
    std::vector<uint8_t> raw;
    int code = 0;
    if (!RRO_HttpGetBytes(url, raw, code) || raw.empty()) return false;
    FILE* f = fopen(destPath.c_str(), "wb");
    if (!f) return false;
    size_t written = fwrite(raw.data(), 1, raw.size(), f);
    fclose(f);
    return written == raw.size();
}

// ---------- AVAudioPlayer Delegate ----------
@interface RROAudioPlayerDelegate : NSObject <AVAudioPlayerDelegate>
@property (nonatomic, assign) std::atomic<bool>* finishFlag;
@end
@implementation RROAudioPlayerDelegate
- (void)audioPlayerDidFinishPlaying:(AVAudioPlayer*)player successfully:(BOOL)flag {
    (void)player; (void)flag;
    if (self.finishFlag) self.finishFlag->store(true, std::memory_order_release);
}
@end

// ---------- Local MP3 Player ----------
static std::mutex g_mp3Mu;
static AVAudioPlayer* g_mp3Player = nil;
static RROAudioPlayerDelegate* g_mp3Del = nil;
static std::atomic<bool> g_mp3Finished{false};

bool RRO_Mp3Play(const std::string& path, float volume01) {
    ensureAudioSession();
    std::lock_guard<std::mutex> lk(g_mp3Mu);
    if (g_mp3Player) { [g_mp3Player stop]; g_mp3Player = nil; }
    g_mp3Finished.store(false, std::memory_order_release);

    NSString* nsPath = [NSString stringWithUTF8String:path.c_str()];
    NSURL* u = nsPath ? [NSURL fileURLWithPath:nsPath] : nil;
    if (!u) return false;
    NSError* err = nil;
    AVAudioPlayer* p = [[AVAudioPlayer alloc] initWithContentsOfURL:u error:&err];
    if (!p || err) return false;
    if (!g_mp3Del) {
        g_mp3Del = [[RROAudioPlayerDelegate alloc] init];
        g_mp3Del.finishFlag = &g_mp3Finished;
    }
    p.delegate = g_mp3Del;
    p.volume = volume01 < 0.0f ? 0.0f : (volume01 > 1.0f ? 1.0f : volume01);
    [p prepareToPlay];
    BOOL ok = [p play];
    if (ok) g_mp3Player = p;
    return ok ? true : false;
}

void RRO_Mp3Pause() {
    std::lock_guard<std::mutex> lk(g_mp3Mu);
    if (g_mp3Player && g_mp3Player.isPlaying) [g_mp3Player pause];
}

void RRO_Mp3Stop() {
    std::lock_guard<std::mutex> lk(g_mp3Mu);
    if (g_mp3Player) { [g_mp3Player stop]; g_mp3Player = nil; }
    g_mp3Finished.store(false, std::memory_order_release);
}

void RRO_Mp3SetVolume(float volume01) {
    std::lock_guard<std::mutex> lk(g_mp3Mu);
    if (g_mp3Player) {
        g_mp3Player.volume = volume01 < 0.0f ? 0.0f : (volume01 > 1.0f ? 1.0f : volume01);
    }
}

bool RRO_Mp3IsPlaying() {
    std::lock_guard<std::mutex> lk(g_mp3Mu);
    return (g_mp3Player && g_mp3Player.isPlaying) ? true : false;
}

bool RRO_Mp3DidFinish() {
    return g_mp3Finished.exchange(false, std::memory_order_acq_rel);
}

// ---------- Document Picker for MP3 ----------
static std::mutex g_pickMu;
static std::string g_pickDestDir;
static std::string g_pickedPath;
static std::string g_pickedName;
static bool g_hasPicked = false;

@interface RROMusicPickerDelegate : NSObject <UIDocumentPickerDelegate>
@end
@implementation RROMusicPickerDelegate
- (void)documentPicker:(UIDocumentPickerViewController*)controller didPickDocumentsAtURLs:(NSArray<NSURL*>*)urls {
    (void)controller;
    NSURL* u = urls.firstObject;
    if (!u) return;
    BOOL scoped = [u startAccessingSecurityScopedResource];
    NSString* fileName = u.lastPathComponent ?: @"track.mp3";
    std::string destDir;
    {
        std::lock_guard<std::mutex> lk(g_pickMu);
        destDir = g_pickDestDir;
    }
    NSString* nsDir = [NSString stringWithUTF8String:destDir.c_str()];
    [[NSFileManager defaultManager] createDirectoryAtPath:nsDir withIntermediateDirectories:YES attributes:nil error:nil];
    NSString* destPath = [nsDir stringByAppendingPathComponent:fileName];
    [[NSFileManager defaultManager] removeItemAtPath:destPath error:nil];
    NSError* err = nil;
    if ([[NSFileManager defaultManager] copyItemAtURL:u toURL:[NSURL fileURLWithPath:destPath] error:&err]) {
        std::lock_guard<std::mutex> lk(g_pickMu);
        g_pickedPath = destPath.UTF8String;
        g_pickedName = fileName.UTF8String;
        g_hasPicked = true;
    }
    if (scoped) [u stopAccessingSecurityScopedResource];
}
@end
static RROMusicPickerDelegate* g_pickDel = nil;

void RRO_Mp3OpenPicker(const std::string& destDir) {
    {
        std::lock_guard<std::mutex> lk(g_pickMu);
        g_pickDestDir = destDir;
    }
    dispatch_async(dispatch_get_main_queue(), ^{
        UIViewController* vc = topMostVC();
        if (!vc) return;
        if (!g_pickDel) g_pickDel = [[RROMusicPickerDelegate alloc] init];
        UIDocumentPickerViewController* picker = nil;
        if (@available(iOS 14.0, *)) {
            picker = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[UTTypeAudio] asCopy:YES];
        } else {
            picker = [[UIDocumentPickerViewController alloc] initWithDocumentTypes:@[@"public.audio"] inMode:UIDocumentPickerModeImport];
        }
        picker.delegate = g_pickDel;
        picker.allowsMultipleSelection = NO;
        [vc presentViewController:picker animated:YES completion:nil];
    });
}

bool RRO_Mp3PollPicked(std::string& outPath, std::string& outName) {
    std::lock_guard<std::mutex> lk(g_pickMu);
    if (!g_hasPicked) return false;
    outPath = g_pickedPath;
    outName = g_pickedName;
    g_hasPicked = false;
    return true;
}

// ---------- Yandex Music Player ----------
static std::mutex g_ymMu;
static AVAudioPlayer* g_ymPlayer = nil;
static RROAudioPlayerDelegate* g_ymDel = nil;
static std::atomic<bool> g_ymFinished{false};

bool RRO_YmPlayFile(const std::string& path, float volume01) {
    ensureAudioSession();
    std::lock_guard<std::mutex> lk(g_ymMu);
    if (g_ymPlayer) { [g_ymPlayer stop]; g_ymPlayer = nil; }
    g_ymFinished.store(false, std::memory_order_release);

    NSString* nsPath = [NSString stringWithUTF8String:path.c_str()];
    NSURL* u = nsPath ? [NSURL fileURLWithPath:nsPath] : nil;
    if (!u) return false;
    NSError* err = nil;
    AVAudioPlayer* p = [[AVAudioPlayer alloc] initWithContentsOfURL:u error:&err];
    if (!p || err) return false;
    if (!g_ymDel) {
        g_ymDel = [[RROAudioPlayerDelegate alloc] init];
        g_ymDel.finishFlag = &g_ymFinished;
    }
    p.delegate = g_ymDel;
    p.volume = volume01 < 0.0f ? 0.0f : (volume01 > 1.0f ? 1.0f : volume01);
    [p prepareToPlay];
    BOOL ok = [p play];
    if (ok) g_ymPlayer = p;
    return ok ? true : false;
}

void RRO_YmPauseOrResume(bool pause) {
    std::lock_guard<std::mutex> lk(g_ymMu);
    if (!g_ymPlayer) return;
    if (pause) [g_ymPlayer pause];
    else [g_ymPlayer play];
}

void RRO_YmStop() {
    std::lock_guard<std::mutex> lk(g_ymMu);
    if (g_ymPlayer) { [g_ymPlayer stop]; g_ymPlayer = nil; }
    g_ymFinished.store(false, std::memory_order_release);
}

void RRO_YmSetVolume(float volume01) {
    std::lock_guard<std::mutex> lk(g_ymMu);
    if (g_ymPlayer) {
        g_ymPlayer.volume = volume01 < 0.0f ? 0.0f : (volume01 > 1.0f ? 1.0f : volume01);
    }
}

void RRO_YmSeekMs(int ms) {
    std::lock_guard<std::mutex> lk(g_ymMu);
    if (g_ymPlayer) {
        g_ymPlayer.currentTime = (NSTimeInterval)ms / 1000.0;
    }
}

bool RRO_YmIsPlaying() {
    std::lock_guard<std::mutex> lk(g_ymMu);
    return (g_ymPlayer && g_ymPlayer.isPlaying) ? true : false;
}

int RRO_YmGetPositionMs() {
    std::lock_guard<std::mutex> lk(g_ymMu);
    return g_ymPlayer ? (int)(g_ymPlayer.currentTime * 1000.0) : 0;
}

int RRO_YmGetDurationMs() {
    std::lock_guard<std::mutex> lk(g_ymMu);
    return g_ymPlayer ? (int)(g_ymPlayer.duration * 1000.0) : 0;
}

bool RRO_YmDidFinish() {
    return g_ymFinished.exchange(false, std::memory_order_acq_rel);
}

// ---------- VK Music WKWebView ----------
static UIViewController* g_vkVC = nil;

@interface RROVkWebVC : UIViewController
@property (nonatomic, strong) WKWebView* webView;
@end
@implementation RROVkWebVC
- (void)viewDidLoad {
    [super viewDidLoad];
    self.view.backgroundColor = [UIColor colorWithWhite:0.08 alpha:1.0];
    WKWebViewConfiguration* cfg = [[WKWebViewConfiguration alloc] init];
    cfg.allowsInlineMediaPlayback = YES;
    self.webView = [[WKWebView alloc] initWithFrame:self.view.bounds configuration:cfg];
    self.webView.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    [self.view addSubview:self.webView];

    UIButton* closeBtn = [UIButton buttonWithType:UIButtonTypeSystem];
    closeBtn.frame = CGRectMake(16, 16, 76, 32);
    closeBtn.backgroundColor = [UIColor colorWithWhite:0.15 alpha:0.85];
    closeBtn.layer.cornerRadius = 10;
    [closeBtn setTitle:@"Закрыть" forState:UIControlStateNormal];
    [closeBtn setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
    [closeBtn addTarget:self action:@selector(closeSelf) forControlEvents:UIControlEventTouchUpInside];
    [self.view addSubview:closeBtn];

    NSURL* u = [NSURL URLWithString:@"https://m.vk.com/audio"];
    if (u) [self.webView loadRequest:[NSURLRequest requestWithURL:u]];
}
- (void)closeSelf {
    [self dismissViewControllerAnimated:YES completion:^{ g_vkVC = nil; }];
}
@end

void RRO_VkMusicOpen() {
    dispatch_async(dispatch_get_main_queue(), ^{
        if (g_vkVC) return;
        UIViewController* top = topMostVC();
        if (!top) return;
        RROVkWebVC* vc = [[RROVkWebVC alloc] init];
        vc.modalPresentationStyle = UIModalPresentationPageSheet;
        g_vkVC = vc;
        [top presentViewController:vc animated:YES completion:nil];
    });
}

void RRO_VkMusicStop() {
    dispatch_async(dispatch_get_main_queue(), ^{
        if (g_vkVC) {
            [g_vkVC dismissViewControllerAnimated:YES completion:^{ g_vkVC = nil; }];
        }
    });
}

bool RRO_VkMusicIsOpen() {
    return g_vkVC != nil;
}
