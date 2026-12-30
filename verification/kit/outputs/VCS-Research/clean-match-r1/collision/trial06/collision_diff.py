"""Only read stock through strict PRX, extent and catalogue checks."""
from strict_stock import checked
LABELS={
    'acceptsBank':(0x088091f4,148),
    'installCollisionBank':(0x08809288,292),
    'releaseCollisionBank':(0x088093ac,508),
    'collisionBounds':(0x088095a8,88),
    'focusCollisionBanks':(0x08809600,624),
    'requestAreaBanks':(0x0880988c,204),
    'inCollisionArea':(0x08809958,44),
    'entityInCollisionArea':(0x08809984,28),
    'dropUnprotectedBanks':(0x088099b0,200),
    'bindCollisionPool':(0x08809a78,12),
    'normalizeArchivePath':(0x08809abc,136),
    'resolveBankSlot':(0x08809d4c,72),
    'overlapSphereBox':(0x088b11e0,200),
    'cacheTriangleHit':(0x088b1a34,128),
    'stringKey':(0x088b4fa8,56),
    'sortNameIndex':(0x088b5234,220)}
SERVICES={
    0x0887f5e4:'retainField',0x0887f6b4:'forgetField',0x089904b0:'clearShapes',0x08abe8f4:'releaseImage',
    0x08ad3220:'streamLocked',0x08ad3698:'streamReady',0x08a114e4:'pauseStreaming',
    0x08ad3610:'drainStreaming',0x0896d084:'refreshWorld',0x08a11504:'resumeStreaming',
    0x08ad33c0:'requestBank',0x08a8e094:'zoneAt',0x08ad375c:'streamBankFlags',
    0x08ad34d8:'bankStreamId',0x08ad3780:'releaseStreamId',0x08b59ee4:'setCase',
    0x08b58974:'stringBytes',0x088b18ec:'intersectTriangle',0x08a9061c:'getCorners',
    0x088b55e4:'nameChecksum'}
GP={
    'models':0x18,'modelCount':0x1de8,'escapeStreamLock':-0x1ba8,'collisionPending':0x1720,
    'collisionPool':-0x7f10,'collisionFlags':-0x7f0c,
    'collisionZones':-0x14d8,'collisionArea':0x1de4}
GLOBALS={
    'releaseCollisionBank':[
        (0xfc,[0x108],1,0x08bc8f70,'defaultCollision'),
        (0x1c8,[0x1d4],1,0x08bc7cf0,'collisionHeap')]}
def stock_bodies():
    return checked(LABELS,GLOBALS,SERVICES)
