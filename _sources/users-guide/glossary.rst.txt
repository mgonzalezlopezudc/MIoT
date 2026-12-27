Glossary
========

Use this appendix to look up a term in the context of the book. Follow the
chapter links for the exchange, assumptions and examples behind each
brief definition.

.. glossary::

   6LoWPAN
      IPv6 over Low-Power Wireless Personal Area Networks. An adaptation
      layer compresses headers and can fragment an IPv6 packet for a
      constrained link. See :doc:`ch-6lowpan`.

   6TiSCH
      IPv6 over the TSCH mode of IEEE 802.15.4, with mechanisms that help
      nodes join and manage their schedule. See :doc:`ch-sixtisch`.

   ACK
      An acknowledgement that a peer received or accepted something at a
      particular layer. An IEEE 802.15.4 link ACK concerns one radio hop.
      MQTT PUBACK concerns one MQTT delivery leg. Neither alone proves
      that a remote application acted on a reading. Compare
      :doc:`ch-ieee802154` and :doc:`ch-mqtt`.

   Airtime
      The time a radio transmission occupies the channel. A longer frame
      or a slower radio setting can increase it. Airtime is not the whole
      delay from sampling to delivery. See :doc:`ch-lorawan` and
      :doc:`ch-reading-results`.

   Association
      A procedure for joining a managed IEEE 802.15.4 network. A device
      discovers a coordinator and obtains network settings before using
      the associated link. See :doc:`ch-ieee802154`.

   BLE
      Bluetooth Low Energy. Devices can advertise, discover one another
      and exchange data in scheduled connection events. See :doc:`ch-ble`.

   Broker
      An intermediary in MQTT that receives publications and forwards them
      to matching subscribers. An acknowledgement from the broker does not
      establish that a subscriber has processed the value. See
      :doc:`ch-mqtt`.

   Cell
      In TSCH, a scheduled opportunity described by a slot offset, a
      channel offset and a role such as transmit or receive. A cell can
      recur on different physical channels. See :doc:`ch-tsch`.

   Class A
      A LoRaWAN device operation in which receive opportunities follow an
      uplink. A reply that misses both windows must wait for another
      opportunity. See :doc:`ch-lorawan` and :doc:`lab-lorawan`.

   CoAP
      Constrained Application Protocol. A client can request a resource,
      observe changes or transfer a larger body in blocks over datagrams.
      See :doc:`ch-coap`.

   Context
      Information shared by endpoints so that omitted fields can be
      reconstructed. For example, a 6LoWPAN context can identify a known
      IPv6 prefix. SCHC uses shared rules for compression. See
      :doc:`ch-6lowpan` and :doc:`ch-schc`.

   Deadline
      The last instant at which a result still meets a stated requirement.
      In the :doc:`energy study <lab-energy>` a reading arriving exactly
      250 ms after sending is timely. Its deadline affects the score
      even though the radio can keep trying after that instant.

   Delivery
      Handoff at a named point in a path. A gateway report, broker receipt
      and subscriber application delivery are different observations. Name
      the endpoint and layer before comparing counts. See
      :doc:`ch-reading-results` and :doc:`lab-lorawan`.

   DODAG
      A destination-oriented directed acyclic graph. RPL nodes choose
      upward paths toward its root using rank and parent selection. See
      :doc:`ch-rpl`.

   Downlink
      Traffic toward a device. In LoRaWAN a Class A device listens for a
      downlink in receive windows following an uplink. See
      :doc:`ch-lorawan`.

   DTLS
      Datagram Transport Layer Security. It protects application traffic
      over a datagram transport while retaining datagram behavior, so the
      application still needs to consider loss and ordering. See
      :doc:`ch-dtls`.

   Fragmentation
      Dividing a packet into pieces that can fit across a link. The
      receiver needs the necessary pieces to reconstruct the packet.
      6LoWPAN supports it in the book's examples. The SCHC example does
      not implement it. See :doc:`ch-6lowpan` and :doc:`ch-schc`.

   Freshness
      How recent a reading is when someone uses it. Its age includes
      any wait between sampling and transmission. Compare a display
      and a recorder in :doc:`ch-design`.

   Gateway
      A role connecting different parts of a system, whose exact work
      depends on the protocol. A LoRaWAN gateway forwards radio receptions
      to a network server. An MQTT-SN gateway connects sensor clients with
      broker messaging. See :doc:`ch-lorawan` and :doc:`ch-mqtt-sn`.

   IEEE 802.15.4
      A family of low-rate wireless physical and MAC layer specifications.
      The book uses a managed network to introduce association, radio
      access and link acknowledgements. See :doc:`ch-ieee802154`.

   Latency
      Time between two named events. Request latency can be short even
      when the returned measurement is old. See :doc:`ch-iot-overview`
      and :doc:`ch-reading-results`.

   Lifetime
      A period after which a particular item or state expires. MQTT 5
      message expiry limits how long an individual message remains useful.
      Session expiry controls how long session state survives a disconnect.
      These are different clocks. See :doc:`ch-mqtt5`.

   LoRa
      A radio modulation used by the LoRaWAN examples. Its data rate and
      radio parameters affect airtime and reception. See :doc:`ch-lorawan`.

   LoRaWAN
      A network protocol that connects devices through radio gateways to a
      network server. Several gateways may report the same uplink. See
      :doc:`ch-lorawan`.

   LwM2M
      Lightweight Machine to Machine. A device management protocol that
      organizes device data into objects, instances and resources. A server
      can read or observe a resource. See :doc:`ch-lwm2m`.

   MAC
      Medium access control. This link-layer function determines how a
      device uses the shared medium, including when it may transmit and
      how it handles link exchanges. See :doc:`ch-ieee802154`.

   MQTT
      A publish-and-subscribe protocol in which clients exchange messages
      through a broker. Topics select interested subscribers. See
      :doc:`ch-mqtt` and :doc:`ch-mqtt5`.

   MQTT-SN
      A sensor network variant of MQTT that can use a gateway and short
      topic identifiers. Its sleeping-client behavior depends on an
      agreement with that gateway. See :doc:`ch-mqtt-sn`.

   MTU
      Maximum transmission unit. The largest packet an interface offers
      to carry at a specified layer. Link headers reduce the space available
      inside a radio frame. See :doc:`ch-6lowpan`.

   Observe
      A CoAP mechanism for receiving notifications about a resource after
      registering interest. Notifications and their sequence information
      help a client follow changes. See :doc:`ch-coap`.

   Parent
      A node selected as an upstream neighbor in a particular protocol.
      An RPL preferred parent provides an upward routing path. A Thread
      child seeks a parent for attachment and exchanges information with
      candidate routers. Do not assume the two selections are the same
      procedure. See :doc:`ch-rpl` and :doc:`ch-thread`.

   Payload
      Data carried inside a packet or frame, viewed at a stated layer. A
      12-byte sensor reading can be the application payload while the radio
      frame also contains headers and an integrity field. See
      :doc:`ch-lorawan` and :doc:`ch-schc`.

   QoS
      Quality of service. In MQTT, levels 0, 1 and 2 describe delivery
      exchanges between peers, including their acknowledgement and retry
      behavior. The publisher-to-broker and broker-to-subscriber legs are
      separate. See :doc:`ch-mqtt`.

   Rank
      A value RPL uses to organize progress toward a DODAG root. A node
      considers rank when selecting an upward parent. It is not simply a
      count of application deliveries. See :doc:`ch-rpl`.

   Resource
      An addressable piece of application information or functionality.
      A CoAP resource can represent a temperature. LwM2M organizes
      resources inside object instances. See :doc:`ch-coap` and
      :doc:`ch-lwm2m`.

   Retained message
      The latest retained MQTT publication stored for a topic. A new
      matching subscriber can receive it without waiting for a fresh
      publication. It is not a history of all readings. See :doc:`ch-mqtt`.

   Retry
      Another transmission or exchange after a sender does not obtain the
      expected result. A lost acknowledgement can cause a retry even when
      the receiver got the original, so the receiver may need to suppress
      duplicates. See :doc:`lab-ble` and :doc:`lab-lorawan`.

   RPL
      The IPv6 Routing Protocol for Low-Power and Lossy Networks. It
      organizes paths toward a root and supports downward reachability.
      See :doc:`ch-rpl`.

   SCHC
      Static Context Header Compression. Endpoints share rules for matching
      and reconstructing fields, allowing a small link payload to represent
      a larger datagram. The book's fixed-rule example has no fragmentation.
      See :doc:`ch-schc` and :doc:`lab-schc`.

   Session
      State associated with a client or protocol relationship beyond an
      individual packet. An MQTT session can retain subscriptions and
      unfinished exchanges across a connection interruption. See
      :doc:`ch-mqtt` and :doc:`ch-mqtt5`.

   Sleep
      A period when a device or radio is unavailable or less active to
      save energy. What remains reachable depends on the protocol. A
      LoRaWAN Class A device opens windows after an uplink, while an
      MQTT-SN sleeping client relies on its gateway. See
      :doc:`ch-lorawan` and :doc:`ch-mqtt-sn`.

   Slotframe
      A repeating group of TSCH timeslots. A scheduled cell recurs when
      its slot offset comes around again. See :doc:`ch-tsch`.

   Thread
      A low-power IPv6 mesh networking protocol. The book's example follows
      a child discovering a parent candidate, not an entire deployed mesh.
      See :doc:`ch-thread`.

   Topic
      A name used to route a publication in MQTT. A subscription filter
      can match one or more names, such as temperatures from several lines.
      See :doc:`ch-mqtt`.

   TSCH
      Time-Slotted Channel Hopping. An IEEE 802.15.4 MAC operation that
      coordinates transmission opportunities and changes channels according
      to a shared schedule. See :doc:`ch-tsch`.

   Uplink
      Traffic from a device toward the network. One LoRaWAN uplink may be
      heard by more than one gateway. See :doc:`ch-lorawan`.
