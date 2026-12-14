//
//  SDL_uikitviewcontroller+Extend.m
//  scrcpy-ios
//
//  Bottom long-press virtual button panel and guide view have been completely
//  removed for unobstructed remote gaming.
//

#import "SDL_uikitviewcontroller+Extend.h"
#import <AVFoundation/AVFoundation.h>
#import <SDL3/SDL.h>

@implementation SDL_uikitviewcontroller (Extend)

- (void)viewDidAppear:(BOOL)animated {
    [super viewDidAppear:animated];

    // Hide the home indicator and defer system bottom/side edge gestures
    // so accidental swipes during gaming do not exit the app.
    SDL_SetHint(SDL_HINT_IOS_HIDE_HOME_INDICATOR, "2");
}

- (void)viewWillLayoutSubviews {
    [super viewWillLayoutSubviews];
}

@end
