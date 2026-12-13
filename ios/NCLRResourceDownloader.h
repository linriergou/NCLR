#import <Foundation/Foundation.h>

extern NSString *const NCLRResourceStorageErrorDomain;

// Resource mirror configuration shared with the Settings screen. The origin is
// whatever the user typed ("http://192.168.1.20:8080", "https://bmclapi2.bangbang93.com", …);
// when it is empty every mirrored request falls back to BMCLAPI.
extern NSString *const NCLRResourceMirrorDefaultsKey;
NSString *NCLRResourceMirrorOrigin(void);
NSString *NCLRResourceMirrorHostName(void);

BOOL NCLRIsResourceSHA1(NSString *value);
BOOL NCLRResourceDataMatches(NSData *data, NSString *sha1, NSNumber *size);
NSString *NCLRResourceSHA1(NSData *data);

typedef void (^NCLRDownloadProgress)(unsigned long long bytes, NSString *host);

@interface NCLRResourceDownloader : NSObject
- (instancetype)initWithConcurrency:(NSInteger)concurrency;
- (instancetype)initWithConfiguration:(NSURLSessionConfiguration *)configuration;
- (NSData *)fetchResource:(NSURL *)officialURL
                   toPath:(NSString *)destination
                     sha1:(NSString *)sha1
                     size:(NSNumber *)size
             preferMirror:(BOOL)preferMirror
               usedMirror:(BOOL *)usedMirror
                 progress:(NCLRDownloadProgress)progress
                    error:(NSError **)error;
- (void)invalidate;
@end
