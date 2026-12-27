Which settings change an existing run?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Start by preserving the version selection of the existing run. The default
version is still 1.3. To use only 1.2 set
``versions = "1.2"``. A client offering ``"1.3 1.2"`` prefers 1.3
when both peers support it. A timeout never changes the offer.

For 1.2, enable :par:`resumptionEnabled` and use tickets or set
``dtls12SessionTicketsEnabled = false`` for session IDs. Legacy
records add an eight-byte explicit nonce. A legacy record with a
connection ID (CID) also carries an inner content type. Ask the
association for its current payload limit before sizing a sample.

Keep callbacks alive through the last notification. With zero
processing delay, the engine can call back before your call returns.
A queued send can fail later through :cpp:`sendError()`. The model
simulates the cost of cryptographic work.

:ned:`DtlsSocketIo` schedules no scenario actions by default. A command
from :ned:`ScenarioManager` acts on its current client or most recently
accepted server association. A server controlling several associations
needs its own handles. Use the sixteen scenarios and verifier in
``examples/dtls`` to check the selected profiles.
