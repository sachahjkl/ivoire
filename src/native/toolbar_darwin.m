#import <AppKit/AppKit.h>
#import "toolbar_darwin.h"

// The piano must continue to receive key releases during a mode change.
@interface IvoireModeControl : NSSegmentedControl
@end
@implementation IvoireModeControl
- (BOOL)acceptsFirstResponder { return NO; }
@end

@interface IvoireToolbar : NSObject <NSToolbarDelegate, NSToolbarItemValidation, NSMenuItemValidation> {
@public
    ToolbarQueue queue;
    uint32_t enabled, selected;
    BOOL french;
}
@property(nonatomic, strong) NSToolbar *bar;
@property(nonatomic, weak) NSWindow *window;
@property(nonatomic, strong) IvoireModeControl *mode;
@property(nonatomic, strong) NSDictionary<NSString *, NSToolbarItem *> *items;
@end

@implementation IvoireToolbar

- (NSArray *)toolbarDefaultItemIdentifiers:(NSToolbar *)toolbar {
    return @[@"mode", NSToolbarFlexibleSpaceItemIdentifier, @"record", @"replay",
             NSToolbarFlexibleSpaceItemIdentifier, @"ports", @"settings"];
}

- (NSArray *)toolbarAllowedItemIdentifiers:(NSToolbar *)toolbar {
    return [self toolbarDefaultItemIdentifiers:toolbar];
}

- (NSToolbarItem *)toolbar:(NSToolbar *)toolbar itemForItemIdentifier:(NSString *)identifier
willBeInsertedIntoToolbar:(BOOL)inserted {
    return self.items[identifier];
}

- (BOOL)validateToolbarItem:(NSToolbarItem *)item {
    return (enabled & item.tag) != 0;
}

- (BOOL)validateMenuItem:(NSMenuItem *)item {
    return (enabled & item.tag) != 0;
}

- (void)request:(id<NSValidatedUserInterfaceItem>)sender {
    enqueue(&queue, enabled, (uint32_t)[sender tag]);
}

- (void)changeMode:(NSSegmentedControl *)sender {
    enqueue(&queue, enabled, sender.selectedSegment == 0 ? FreePlay : Workshop);
    // AppKit selects immediately. The event loop can reject a stale request.
    sender.selectedSegment = (selected & FreePlay) ? 0 : 1;
}

- (NSMenuItem *)command:(NSInteger)tag title:(NSString *)title {
    NSMenuItem *item = [[NSMenuItem alloc] initWithTitle:title action:@selector(request:) keyEquivalent:@""];
    item.target = self;
    item.tag = tag;
    item.enabled = (enabled & tag) != 0;
    return item;
}

- (void)updateMode {
    NSToolbarItem *item = self.items[@"mode"];
    item.label = french ? @"Mode de jeu" : @"Play Mode";
    item.paletteLabel = item.label;
    item.toolTip = item.label;
    item.tag = FreePlay | Workshop;
    item.enabled = [self validateToolbarItem:item];
    self.mode.enabled = item.enabled;
    self.mode.selectedSegment = (selected & FreePlay) ? 0 : 1;

    NSMenuItem *root = [[NSMenuItem alloc] initWithTitle:item.label action:nil keyEquivalent:@""];
    root.submenu = [[NSMenu alloc] initWithTitle:item.label];
    root.enabled = item.enabled;
    for (NSInteger i = 0; i < 2; i++) {
        NSString *title = i ? (french ? @"Atelier" : @"Workshop") : (french ? @"Jeu libre" : @"Free Play");
        [self.mode setLabel:title forSegment:i];
        [self.mode setToolTip:title forSegment:i];
        NSMenuItem *choice = [self command:i ? Workshop : FreePlay title:title];
        choice.image = [NSImage imageWithSystemSymbolName:i ? @"music.note.list" : @"pianokeys"
                               accessibilityDescription:nil];
        choice.state = i == self.mode.selectedSegment ? NSControlStateValueOn : NSControlStateValueOff;
        [root.submenu addItem:choice];
    }
    [self.mode sizeToFit];
    item.menuFormRepresentation = root;
}

- (void)setItem:(NSString *)key command:(NSInteger)tag symbol:(NSString *)symbol title:(NSString *)title
           hint:(NSString *)hint {
    NSToolbarItem *item = self.items[key];
    item.label = title;
    item.paletteLabel = title;
    item.toolTip = hint;
    item.image = [NSImage imageWithSystemSymbolName:symbol accessibilityDescription:hint];
    item.target = self;
    item.action = @selector(request:);
    item.tag = tag;
    item.enabled = [self validateToolbarItem:item];
    NSMenuItem *choice = [self command:tag title:title];
    choice.image = item.image;
    item.menuFormRepresentation = choice;
}

- (void)refresh {
    [self updateMode];
    if (selected & RecordTake) {
        NSString *stop = french ? @"Arrêter l’enregistrement" : @"Stop Recording";
        [self setItem:@"record" command:StopRecord symbol:@"stop.circle.fill" title:stop hint:stop];
    } else {
        [self setItem:@"record" command:RecordTake symbol:@"record.circle"
                title:french ? @"Enregistrer" : @"Record"
                 hint:french ? @"Enregistrer une nouvelle prise" : @"Record a new take"];
    }
    if (selected & ReplayTake) {
        NSString *stop = french ? @"Arrêter la lecture" : @"Stop Playback";
        [self setItem:@"replay" command:StopReplay symbol:@"stop.fill" title:stop hint:stop];
    } else {
        [self setItem:@"replay" command:ReplayTake symbol:@"play.fill"
                title:french ? @"Réécouter" : @"Replay"
                 hint:french ? @"Réécouter la prise" : @"Replay the take"];
    }
    [self setItem:@"ports" command:Ports symbol:@"waveform" title:@"MIDI / OSC"
             hint:french ? @"Configurer les ports MIDI et OSC" : @"Configure MIDI and OSC ports"];
    [self setItem:@"settings" command:Settings symbol:@"gearshape"
            title:french ? @"Réglages" : @"Settings"
             hint:french ? @"Ouvrir les réglages" : @"Open Settings"];
}

- (instancetype)init {
    if (!(self = [super init])) return nil;
    NSMutableDictionary *items = [NSMutableDictionary dictionary];
    for (NSString *key in @[@"mode", @"record", @"replay", @"ports", @"settings"]) {
        items[key] = [[NSToolbarItem alloc] initWithItemIdentifier:key];
    }
    self.items = items;
    self.mode = [[IvoireModeControl alloc] initWithFrame:NSZeroRect];
    self.mode.segmentCount = 2;
    self.mode.trackingMode = NSSegmentSwitchTrackingSelectOne;
    self.mode.segmentStyle = NSSegmentStyleTexturedRounded;
    self.mode.target = self;
    self.mode.action = @selector(changeMode:);
    self.mode.refusesFirstResponder = YES;
    self.items[@"mode"].view = self.mode;
    self.items[@"mode"].visibilityPriority = NSToolbarItemVisibilityPriorityHigh;
    selected = FreePlay;
    [self refresh];

    self.bar = [[NSToolbar alloc] initWithIdentifier:@"Ivoire.Piano"];
    self.bar.displayMode = NSToolbarDisplayModeIconOnly;
    self.bar.sizeMode = NSToolbarSizeModeSmall;
    self.bar.delegate = self;
    return self;
}
@end

void *ivoire_toolbar_open(void *handle) {
    @autoreleasepool {
        NSWindow *window = (__bridge NSWindow *)handle;
        IvoireToolbar *owner = [IvoireToolbar new];
        owner.window = window;
        window.titleVisibility = NSWindowTitleHidden;
        window.toolbarStyle = NSWindowToolbarStyleUnifiedCompact;
        window.toolbar = owner.bar;
        owner.bar.visible = YES;
        return (__bridge_retained void *)owner;
    }
}

void ivoire_toolbar_close(void *handle) {
    @autoreleasepool {
        IvoireToolbar *owner = (__bridge_transfer IvoireToolbar *)handle;
        if (owner.window.toolbar == owner.bar) owner.window.toolbar = nil;
        owner.bar.delegate = nil;
    }
}

void ivoire_toolbar_update(void *handle, uint32_t enabled, uint32_t selected, uint32_t french) {
    IvoireToolbar *owner = (__bridge IvoireToolbar *)handle;
    if (owner->enabled == enabled && owner->selected == selected && owner->french == french) return;
    @autoreleasepool {
        owner->enabled = enabled;
        owner->selected = selected;
        owner->french = french;
        [owner refresh];
    }
}

uint32_t ivoire_toolbar_next(void *handle, uint32_t enabled) {
    IvoireToolbar *owner = (__bridge IvoireToolbar *)handle;
    return dequeue(&owner->queue, enabled);
}
