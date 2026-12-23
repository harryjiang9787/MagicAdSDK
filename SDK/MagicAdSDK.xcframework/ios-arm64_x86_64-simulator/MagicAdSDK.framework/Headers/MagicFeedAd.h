//
//  MagicFeedAd.h
//  MagicAdOS
//
//  Created by Harry Jiang on 15/5/25.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <MagicAdSDK/MagicAdError.h>
#import <MagicAdSDK/MagicAdDelegate.h>

NS_ASSUME_NONNULL_BEGIN

@class MagicFeedAd;

@protocol MagicFeedAdDelegate <NSObject>
@optional
//广告加载完成
-(void)onMgcFeedAdLoaded:(MagicFeedAd *)feedAd;

//广告加载失败
-(void)onMgcFeedAdError:(MagicFeedAd *)feedAd error:(MagicAdError *)err;

//广告点击后回调
-(void)onMgcFeedAdClick:(MagicFeedAd *)feedAd;

//广告按钮点击关闭后回调
-(void)onMgcFeedAdClose:(MagicFeedAd *)feedAd;

//广告展示曝光回调
-(void)onMgcFeedAdDidExposure:(MagicFeedAd *)feedAd;

//广告数据回调
-(void)onMgcFeedAdData:(MagicFeedAd *)feedAd data:(NSDictionary *)data;

//广告内跳落地页打开回调
-(void)onMgcFeedAdLandingPageStart:(MagicFeedAd *)feedAd;

//广告内跳落地页关闭回调
-(void)onMgcFeedAdLandingPageClose:(MagicFeedAd *)feedAd;
@end

@interface MagicFeedAd : NSObject

/**
 是否禁用缓存。
 YES = 直投模式：不读表、不写表、不比价，直接使用本次网络请求的广告；
 NO  = 竞价模式：每次请求都入表参与比价。
 为兼容旧版本保留；SDK 内部据此映射到缓存模式。
 **/
@property (nonatomic, assign)BOOL disableCache;

/**
 初始化
 **/
- (instancetype)initWithAdId:(NSString*)tagId size:(CGSize)size controller:(UIViewController * _Nullable)controller delegate:(id<MagicFeedAdDelegate> _Nullable)delegate;

/**
 初始化
 **/
- (instancetype)initWithAdId:(NSString*)tagId size:(CGSize)size extra:(NSDictionary<NSString *,NSString *> *)extra controller:(UIViewController * _Nullable)controller delegate:(id<MagicFeedAdDelegate> _Nullable)delegate;

/**
 加载广告
 */
- (void)loadAd;

/**
 获取广告视图
 */
- (UIView *)getView;


/**
 是否是视频广告
 */
- (BOOL)isVideo;

/**
 重设ViewController
 */
- (void)resetViewController:(UIViewController *)controller;

/**
 重设代理
 */
- (void)resetDelegate:(id<MagicFeedAdDelegate> _Nullable)delegate;

/**
 视频是否正在播放
 */
- (BOOL)isPlaying;

/**
 暂停视频
 */
- (void)pauseVideo;

/**
 播放视频
 */
- (void)playVideo;

/**
 销毁广告
 */
- (void)destroy;

/**
 获取真实宽高
 */
- (CGSize)getADRealSize;

/**
 获取extra信息
 */
- (NSDictionary *)getExtraData;

/**
 获取tagId
 */
- (NSString *)getTagId;

/**
 获取竞价数据
 */
- (NSInteger)getBidPrice;

/**
 获取素材id（创意id crid）
 广告ready时返回，否则返回"0"
 */
- (NSString *)getMaterialId;

/**
 获取素材链接
 广告ready时返回，图片广告返回图片链接，视频广告返回视频链接，否则返回空字符串
 */
- (NSString *)getMaterialUrl;

/**
 广告是否超时
 */
- (BOOL) isDataTimeout;

/**
 有效缓存条数
 */
- (NSInteger) hasCache;

/**
 增加缓存
 广告缓存加载，可设置1-4条，如果设置数和缓存总数之和超过4，那么新缓存的数量为4减去已缓存的数量
 */
- (void) loadCache:(NSInteger)count delegate:(id<MagicAdLoadDelegate> _Nullable)delegate;

/**
 竞价失败回调
 winPrice 整数分
 reason
      * 101：出价低
      * 102：超时
      * 103：广告主被屏蔽
      * 104：文案被屏蔽
      * 105：素材被屏蔽
      * 106：媒体的其他原因
      * 107：内部问题或报错
 */
- (void) lossTracker:(NSInteger) winPrice reason:(NSString *)reason;

/**
 竞价胜出打点（sdk_period_tracker 的 win 阶段）
 只有宿主知道该广告是否最终胜出，需要在胜出时主动调用
 */
- (void) winTracker;
@end

NS_ASSUME_NONNULL_END
