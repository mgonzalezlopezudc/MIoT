const results = [
  {
    "study": "Building",
    "label": "RoutedLight",
    "config": "RoutedLight",
    "directory": "matter",
    "run": "RoutedLight-0-20261229-19:50:59-1752401",
    "seed": "0",
    "seconds": 11.0,
    "metrics": {
      "Completed": 2,
      "Retries": 0,
      "Commands": 1
    }
  },
  {
    "study": "Building",
    "label": "RoutedSleepyLight",
    "config": "RoutedSleepyLight",
    "directory": "matter",
    "run": "RoutedSleepyLight-0-20261229-19:51:00-1752456",
    "seed": "0",
    "seconds": 11.0,
    "metrics": {
      "Completed": 2,
      "Retries": 0,
      "Commands": 1
    }
  },
  {
    "study": "Building",
    "label": "RoutedReparent",
    "config": "RoutedReparent",
    "directory": "matter",
    "run": "RoutedReparent-0-20261229-19:51:00-1752479",
    "seed": "0",
    "seconds": 100.0,
    "metrics": {
      "Completed": 3,
      "Retries": 1,
      "Commands": 1
    }
  },
  {
    "study": "Building",
    "label": "HaLow echo",
    "config": "S1gWake",
    "directory": "access",
    "run": "S1gWake-0-20261229-19:51:01-1752502",
    "seed": "1",
    "seconds": 4.0,
    "metrics": {
      "Echoes at UDP": 6,
      "At application": 4
    }
  },
  {
    "study": "Farm",
    "label": "LoRaWAN \u00b7 100 m",
    "config": "FirstWindow",
    "directory": "lorawan",
    "run": "FirstWindow-0-20261229-19:51:01-1752548",
    "seed": "0",
    "seconds": 6.0,
    "metrics": {
      "Delivered": 1,
      "Estimated mJ": 6.036
    }
  },
  {
    "study": "Farm",
    "label": "NB-IoT \u00b7 100 m",
    "config": "NbRadio",
    "directory": "access",
    "run": "NbRadio-0-20261229-19:51:02-1752571",
    "seed": "1",
    "seconds": 4.0,
    "metrics": {
      "Delivered": 1,
      "Estimated mJ": 54.833
    }
  },
  {
    "study": "Farm",
    "label": "LTE-M \u00b7 100 m",
    "config": "LteRadio",
    "directory": "access",
    "run": "LteRadio-0-20261229-19:51:02-1752593",
    "seed": "1",
    "seconds": 4.0,
    "metrics": {
      "Delivered": 1,
      "Estimated mJ": 54.113
    }
  },
  {
    "study": "Farm",
    "label": "HaLow \u00b7 100 m",
    "config": "S1g",
    "directory": "access",
    "run": "S1g-0-20261229-19:51:03-1752641",
    "seed": "1",
    "seconds": 4.0,
    "metrics": {
      "Delivered": 1,
      "Estimated mJ": 80.136
    }
  },
  {
    "study": "Farm",
    "label": "LoRaWAN \u00b7 1000 m",
    "config": "FirstWindow",
    "directory": "lorawan",
    "run": "FirstWindow-0-20261229-19:51:03-1752664",
    "seed": "0",
    "seconds": 6.0,
    "metrics": {
      "Delivered": 1,
      "Estimated mJ": 6.036
    }
  },
  {
    "study": "Farm",
    "label": "NB-IoT \u00b7 1000 m",
    "config": "NbRadio",
    "directory": "access",
    "run": "NbRadio-0-20261229-19:51:04-1752687",
    "seed": "1",
    "seconds": 4.0,
    "metrics": {
      "Delivered": 1,
      "Estimated mJ": 54.833
    }
  },
  {
    "study": "Farm",
    "label": "LTE-M \u00b7 1000 m",
    "config": "LteRadio",
    "directory": "access",
    "run": "LteRadio-0-20261229-19:51:04-1752733",
    "seed": "1",
    "seconds": 4.0,
    "metrics": {
      "Delivered": 1,
      "Estimated mJ": 54.113
    }
  },
  {
    "study": "Farm",
    "label": "HaLow \u00b7 1000 m",
    "config": "S1g",
    "directory": "access",
    "run": "S1g-0-20261229-19:51:05-1752756",
    "seed": "1",
    "seconds": 4.0,
    "metrics": {
      "Delivered": 1,
      "Estimated mJ": 80.136
    }
  },
  {
    "study": "Factory",
    "label": "6TiSCH \u00b7 Fixed",
    "config": "Fixed",
    "directory": "sixtisch",
    "run": "Fixed-0-20261229-19:51:05-1752778",
    "seed": "0",
    "seconds": 18.0,
    "metrics": {
      "Offered": 40,
      "Received": 20,
      "By 250 ms": 1
    }
  },
  {
    "study": "Factory",
    "label": "6TiSCH \u00b7 Hopping",
    "config": "Hopping",
    "directory": "sixtisch",
    "run": "Hopping-0-20261229-19:51:06-1752825",
    "seed": "0",
    "seconds": 18.0,
    "metrics": {
      "Offered": 40,
      "Received": 40,
      "By 250 ms": 1
    }
  },
  {
    "study": "Factory",
    "label": "6TiSCH \u00b7 Adaptive",
    "config": "Adaptive",
    "directory": "sixtisch",
    "run": "Adaptive-0-20261229-19:51:06-1752848",
    "seed": "0",
    "seconds": 18.0,
    "metrics": {
      "Offered": 40,
      "Received": 40,
      "By 250 ms": 40
    }
  },
  {
    "study": "Factory",
    "label": "RPL \u00b7 RootFailover",
    "config": "RootFailover",
    "directory": "rpl",
    "run": "RootFailover-0-20261229-19:51:07-1752870",
    "seed": "0",
    "seconds": 20.0,
    "metrics": {
      "Sent": 68,
      "At node 3": 35
    }
  },
  {
    "study": "Factory",
    "label": "RPL \u00b7 MulticastTree",
    "config": "MulticastTree",
    "directory": "rpl",
    "run": "MulticastTree-0-20261229-19:51:07-1752946",
    "seed": "0",
    "seconds": 14.0,
    "metrics": {
      "Sent": 36,
      "At node 3": 36
    }
  },
  {
    "study": "Factory",
    "label": "MeshRadio",
    "config": "MeshRadio",
    "directory": "ble",
    "run": "MeshRadio-0-20261229-19:51:08-1752977",
    "seed": "0",
    "seconds": 0.15,
    "metrics": {
      "Delivered": 1,
      "Relayed": 1
    }
  },
  {
    "study": "Factory",
    "label": "MeshRadioCollision",
    "config": "MeshRadioCollision",
    "directory": "ble",
    "run": "MeshRadioCollision-0-20261229-19:51:09-1753024",
    "seed": "0",
    "seconds": 0.15,
    "metrics": {
      "Delivered": 0,
      "Relayed": 0
    }
  },
  {
    "study": "Telemetry",
    "label": "Cache false",
    "config": "ReverseProxyCache",
    "directory": "coap",
    "run": "ReverseProxyCache-0-20261229-19:51:09-1753046",
    "seed": "0",
    "seconds": 15.0,
    "metrics": {
      "Completed": 100,
      "At origin": 100
    }
  },
  {
    "study": "Telemetry",
    "label": "Cache true",
    "config": "ReverseProxyCache",
    "directory": "coap",
    "run": "ReverseProxyCache-0-20261229-19:51:10-1753093",
    "seed": "0",
    "seconds": 15.0,
    "metrics": {
      "Completed": 100,
      "At origin": 1
    }
  },
  {
    "study": "Telemetry",
    "label": "MQTT",
    "config": "General",
    "directory": "mqtt",
    "run": "General-0-20261229-19:51:10-1753116",
    "seed": "0",
    "seconds": 8.0,
    "metrics": {
      "Delivered": 100
    }
  },
  {
    "study": "Telemetry",
    "label": "MQTTSN",
    "config": "General",
    "directory": "mqttsn",
    "run": "General-0-20261229-19:51:11-1753162",
    "seed": "0",
    "seconds": 8.0,
    "metrics": {
      "Delivered": 100
    }
  },
  {
    "study": "Telemetry",
    "label": "AlwaysReachable",
    "config": "AlwaysReachable",
    "directory": "lwm2m",
    "run": "AlwaysReachable-0-20261229-19:51:11-1753185",
    "seed": "0",
    "seconds": 200.0,
    "metrics": {
      "Succeeded": 2,
      "Discarded": 0
    }
  },
  {
    "study": "Telemetry",
    "label": "TimelyWake",
    "config": "TimelyWake",
    "directory": "lwm2m",
    "run": "TimelyWake-0-20261229-19:51:12-1753207",
    "seed": "0",
    "seconds": 200.0,
    "metrics": {
      "Succeeded": 2,
      "Discarded": 0
    }
  },
  {
    "study": "Telemetry",
    "label": "Expired",
    "config": "Expired",
    "directory": "lwm2m",
    "run": "Expired-0-20261229-19:51:12-1753255",
    "seed": "0",
    "seconds": 350.0,
    "metrics": {
      "Succeeded": 1,
      "Discarded": 1
    }
  },
  {
    "study": "Building",
    "label": "BorderMatter",
    "config": "BorderMatter",
    "directory": "thread",
    "run": "BorderMatter-0-20261229-19:51:13-1753278",
    "seed": "0",
    "seconds": 14.0,
    "metrics": {
      "Completed": 3,
      "Discovered": 1,
      "Commands": 1
    }
  },
  {
    "study": "Building",
    "label": "BorderMatterRetry",
    "config": "BorderMatterRetry",
    "directory": "thread",
    "run": "BorderMatterRetry-0-20261229-19:51:13-1753374",
    "seed": "0",
    "seconds": 14.0,
    "metrics": {
      "Completed": 2,
      "Discovered": 1,
      "Commands": 1
    }
  },
  {
    "study": "Building",
    "label": "BorderMatterExpired",
    "config": "BorderMatterExpired",
    "directory": "thread",
    "run": "BorderMatterExpired-0-20261229-19:51:14-1753458",
    "seed": "0",
    "seconds": 14.0,
    "metrics": {
      "Completed": 0,
      "Discovered": 0,
      "Commands": 0
    }
  },
  {
    "study": "Factory",
    "label": "MeshRadioSegments",
    "config": "MeshRadioSegments",
    "directory": "ble",
    "run": "MeshRadioSegments-0-20261229-19:51:15-1753532",
    "seed": "0",
    "seconds": 0.6,
    "metrics": {
      "Delivered": 1,
      "Retries": 0,
      "Expired": 0
    }
  },
  {
    "study": "Factory",
    "label": "MeshRadioRecovery",
    "config": "MeshRadioRecovery",
    "directory": "ble",
    "run": "MeshRadioRecovery-0-20261229-19:51:15-1753605",
    "seed": "0",
    "seconds": 0.6,
    "metrics": {
      "Delivered": 1,
      "Retries": 1,
      "Expired": 0
    }
  },
  {
    "study": "Factory",
    "label": "MeshRadioIncomplete",
    "config": "MeshRadioIncomplete",
    "directory": "ble",
    "run": "MeshRadioIncomplete-0-20261229-19:51:16-1753680",
    "seed": "0",
    "seconds": 0.6,
    "metrics": {
      "Delivered": 0,
      "Retries": 0,
      "Expired": 1
    }
  }
];
